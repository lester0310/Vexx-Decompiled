#!/usr/bin/env python3
"""Give functions their real names. The only tool that renames.

Input is tools/names/names.tsv, one row per function:

    address     0x800BC8E4
    name        SetHideTime__6CActorFf, in the PS2 spelling that symbols.txt uses (see mangle.py)
    evidence    PS2       the PS2 build has this symbol and the code agrees
                STRING    a text in the game names it
                INFERRED  described from what the code does; not a recovered name
    confidence  high, medium or low
    date        when the row was added
    note        what supports the name

It changes symbols.txt, the sources, tools/sym_fixups.json and the few files that list
function names. It does not rename files or units: splits.txt, configure.py and a name such
as `game/fn_801ae710` stay as they are. To find a function by its old name, search names.tsv
for its address.

A template name (`begin__Q25x_std46list<...>Fv`) is not a C identifier. The source then uses
the name with `_` for each other character, and tools/sym_fixups.json gets a pair for every
object that uses it. The build must be up to date for this, because the objects are read.

After --write, build and look at `git diff config/GJXP51/symbols.txt`: dtk knows some SDK
functions by name and then renames their data and callees itself, but not in the sources.

Everything is checked before the first file is written. Without --write nothing changes.

    python3 tools/names/rename.py                 # dry run
    python3 tools/names/rename.py --write
    python3 tools/names/rename.py --limit 20      # only the first 20 open rows
    python3 tools/names/rename.py --correct       # a changed row also replaces an earlier name
"""
import argparse
import collections
import csv
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mangle  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
NAMES = "tools/names/names.tsv"
SYMBOLS = "config/GJXP51/symbols.txt"
FIXUPS = "tools/sym_fixups.json"
OBJECTS = "build/GJXP51/src"
NM = "build/binutils/powerpc-eabi-nm"
OTHER_FILES = [
    "config/GJXP51/config.yml",
    "docs/asm-exceptions.md",  # tests/test_asm_exceptions.py compares it with asmcheck.py
    "tools/asmcheck.py",
    "tools/verify_unit.py",
]
SUFFIXES = {".c", ".cpp", ".h", ".hpp", ".inc"}
COLUMNS = ["address", "name", "evidence", "confidence", "date", "note"]
EVIDENCE = ("PS2", "STRING", "INFERRED")
CONFIDENCE = ("high", "medium", "low")
IDENTIFIER = re.compile(r"[A-Za-z_]\w*")
UNNAMED = re.compile(r"fn_(?:0x)?[0-9A-F]{8}")
# A symbol, but not a path (`game/fn_...`) or a file (`fn_80162088.o`, a key of sym_fixups.json).
TOKEN = re.compile(r"(?<![\w/])[A-Za-z_]\w*(?!\.(?:cpp|hpp|c|h|o|s|md|inc)\b)")
COMMENT = re.compile(r"//[^\n]*|/\*.*?\*/", re.S)


class NameErrors(Exception):
    pass


def read_names(path):
    with open(path, newline="") as f:
        reader = csv.DictReader(f, delimiter="\t")
        rows = list(reader)
        if reader.fieldnames != COLUMNS:
            raise NameErrors("%s: the columns must be %s" % (path, ", ".join(COLUMNS)))
    errors, seen = [], set()
    for row in rows:
        where = "%s %s: " % (row["address"], row["name"])
        if None in row or None in row.values():
            errors.append(where + "wrong number of columns")
            continue
        if not re.fullmatch(r"0x[0-9A-F]{8}", row["address"]):
            errors.append(where + "bad address")
        if row["evidence"] not in EVIDENCE or row["confidence"] not in CONFIDENCE:
            errors.append(where + "bad evidence or confidence")
        if not re.fullmatch(r"\d{4}-\d\d-\d\d", row["date"]):
            errors.append(where + "bad date")
        if not row["name"] or re.search(r"\s", row["name"]) or UNNAMED.fullmatch(row["name"]):
            errors.append(where + "not a name")
        if row["address"] in seen:
            errors.append(where + "the address is listed twice")
        seen.add(row["address"])
    if errors:
        raise NameErrors("\n".join(errors))
    return rows


def safe(name):
    """The spelling for the source: the name itself, or `_` for each character C does not allow."""
    return re.sub(r"\W", "_", name)


def mangled(name):
    """True for a method in the PS2 spelling, which the compiler never makes itself. A correction can replace it."""
    klass, _ = mangle.split(name)
    return bool(klass)


def functions(symbols):
    return {"0x" + m[2].upper(): m[1] for m in re.finditer(
        r"^(\S+) = \.\w+:0x([0-9A-Fa-f]{8});.*\btype:function\b", symbols, re.M)}


def object_symbols(root, wanted):
    """Map each wanted name -> the compiled objects that contain it."""
    objects = sorted((root / OBJECTS).rglob("*.o"))
    if not objects:
        raise NameErrors("no compiled objects in %s: build first" % (root / OBJECTS))

    def names(part):
        return subprocess.run([str(root / NM), "-A"] + [str(p) for p in part],
                              capture_output=True, text=True, check=True).stdout.splitlines()

    uses = collections.defaultdict(set)
    with ThreadPoolExecutor(6) as pool:
        for lines in pool.map(names, [objects[i::24] for i in range(24) if objects[i::24]]):
            for line in lines:
                name = line.split()[-1]
                if name in wanted:
                    uses[name].add(line.split(":", 1)[0].rsplit("/", 1)[-1])
    return uses


def plan(rows, symbols, sources, fixups, limit=None, correct=False):
    """Return {old name: new name} for the open rows, or raise NameErrors.

    `sources` are the texts of the source files.
    """
    current = functions(symbols)
    taken = set(re.findall(r"^(\S+) = ", symbols, re.M))
    words = set()
    for text in sources:
        words.update(IDENTIFIER.findall(COMMENT.sub(" ", text)))
    paired = collections.defaultdict(set)
    for entries in fixups.values():
        for entry in entries:
            paired[entry[0]].add(entry[1])
    count = collections.Counter(r["name"] for r in rows)
    spelled = collections.Counter(safe(r["name"]) for r in rows)
    # Names that another row takes away from their function in the same run: a swap is fine.
    leaving = {current[r["address"]] for r in rows
               if correct and current.get(r["address"], r["name"]) != r["name"] and mangled(current[r["address"]])}
    mapping, errors = {}, []
    for row in rows:
        address, name = row["address"], row["name"]
        old = current.get(address, "")
        where = "%s %s: " % (address, name)
        if address not in current:
            errors.append(where + "no function at this address in symbols.txt")
        elif count[name] > 1 or spelled[safe(name)] > 1:
            errors.append(where + "used for more than one function")
        elif old == name:
            continue
        elif not UNNAMED.fullmatch(old) and not (correct and IDENTIFIER.fullmatch(old) and mangled(old) and not paired[old]):
            errors.append(where + "symbols.txt already names it " + old)
        elif name in taken and name not in leaving:
            errors.append(where + "symbols.txt has this name at another address")
        elif paired[safe(name)] - {old}:
            errors.append(where + "sym_fixups.json uses the spelling for " + ", ".join(paired[safe(name)] - {old}))
        elif safe(name) in words and paired[safe(name)] != {old} and name not in leaving:
            errors.append(where + "the sources already use this name")
        else:
            mapping[old] = name
    if errors:
        raise NameErrors("\n".join(errors))
    return dict(list(mapping.items())[:limit])


def rename_text(text, mapping, spell=safe):
    count = 0

    def replace(m):
        nonlocal count
        if m[0] not in mapping:
            return m[0]
        count += 1
        return spell(mapping[m[0]])

    return TOKEN.sub(replace, text), count


def rename_fixups(fixups, mapping, uses):
    """Return the new table: pairs point to the new names, and template names get their pairs."""
    unseen = sorted(old for old, name in mapping.items() if safe(name) != name and not uses.get(old))
    if unseen:
        raise NameErrors("no compiled object contains %s: build first" % ", ".join(unseen))
    table = {}
    for obj, entries in fixups.items():
        table[obj] = []
        for source, target, *flags in entries:
            stub = re.match(r"_GLOBAL_\.[ID]\.", source)  # named after the first symbol of the file
            first = source[stub.end():] if stub else source
            if first in mapping:
                source = (stub[0] if stub else "") + safe(mapping[first])
            target = mapping.get(target, target)
            if source != target or flags:
                table[obj].append([source, target] + flags)
    for old, name in mapping.items():
        if safe(name) == name:
            continue
        for obj in sorted(uses.get(old, ())):
            # Also next to a pair of the compiler's own spelling: that one can be out of use,
            # and the finished object does not show which spelling it came from.
            entries = table.setdefault(obj, [])
            if [safe(name), name] not in entries:
                entries.append([safe(name), name])
    return {obj: entries for obj, entries in table.items() if entries or not fixups.get(obj)}


def read(path):
    # Bytes in, bytes out: keep line endings and any byte that is not UTF-8.
    return path.read_bytes().decode("utf-8", "surrogateescape")


def run(root, rows, write=False, limit=None, exclude=(), correct=False):
    """Rename in the tree at `root`. Return (names, files, replacements)."""
    skip = {root / e for e in exclude}
    sources = {p: read(p) for p in sorted((root / "src").rglob("*")) if p.suffix in SUFFIXES and p not in skip}
    symbols = read(root / SYMBOLS)
    fixups = json.loads(read(root / FIXUPS))
    mapping = plan(rows, symbols, sources.values(), fixups, limit, correct)
    uses = object_symbols(root, set(mapping)) if mapping else {}
    texts = dict(sources)
    texts.update({root / f: read(root / f) for f in OTHER_FILES})
    changed, total = {}, 0
    for path, text in texts.items():
        new, count = rename_text(text, mapping)
        if count:
            changed[path], total = new, total + count
    # symbols.txt has the full name, also when it is not a C identifier.
    new, count = rename_text(symbols, mapping, spell=str)
    if count:
        changed[root / SYMBOLS], total = new, total + count
    table = rename_fixups(fixups, mapping, uses)
    if table != fixups:
        changed[root / FIXUPS] = json.dumps(table, indent=1) + "\n"
    if write:
        for path, text in changed.items():
            path.write_bytes(text.encode("utf-8", "surrogateescape"))
    return mapping, changed, total


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true", help="change the files (default: dry run)")
    ap.add_argument("--limit", type=int, help="rename only the first N open rows")
    ap.add_argument("--correct", action="store_true", help="also replace a method name that symbols.txt has now by the one in the table")
    ap.add_argument("--exclude", action="append", default=[], metavar="FILE", help="source file to leave alone")
    ap.add_argument("--root", type=Path, default=ROOT)
    ap.add_argument("--table", type=Path, help="default: " + NAMES)
    a = ap.parse_args()
    root = a.root.resolve()
    try:
        rows = read_names(a.table or root / NAMES)
        mapping, changed, total = run(root, rows, a.write, a.limit, a.exclude, a.correct)
    except NameErrors as error:
        print("%s\nnothing was changed" % error, file=sys.stderr)
        return 1
    print("%s%d functions, %d replacements in %d files"
          % ("" if a.write else "dry run: ", len(mapping), total, len(changed)))
    if a.write:
        import mark_inferred  # it imports this module
        marked, lost = mark_inferred.run(root, write=True)
        print("comments of inferred names updated in %d files" % len(marked))
        for name in lost:
            print("no single definition found for the comment of " + name)
        return 1 if lost else 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
