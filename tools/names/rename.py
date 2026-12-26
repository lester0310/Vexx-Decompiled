#!/usr/bin/env python3
"""Give functions and data their real names. The only tool that renames.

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

An old name with `::` (`CLevel::AddMicrophone`) comes from an early hand-made list. --correct replaces it when its
address is in reviewed.tsv. The spelling that a source uses for it (`CLevel_AddMicrophone`, from its pair in
sym_fixups.json) changes too. A real method `CLevel::AddMicrophone` in a source stays: change it by hand if it is wrong.

With --data it does the same for data: the table is tools/names/data_names.tsv, with the same columns,
the old names are `lbl_XXXXXXXX`, and an address counts only when symbols.txt has an object there.
Two objects cannot get the same name (a `static` of two files): leave such rows out.

Everything is checked before the first file is written. Without --write nothing changes.

    python3 tools/names/rename.py                 # dry run
    python3 tools/names/rename.py --write
    python3 tools/names/rename.py --limit 20      # only the first 20 open rows
    python3 tools/names/rename.py --correct       # a changed row also replaces an earlier name

--retract takes wrong names back to `fn_` or `lbl_` where --correct cannot replace them (a template name). It takes only the
rows that reviewed.tsv lists and whose name differs from the one in symbols.txt. Build after it, then rename as usual.
    python3 tools/names/rename.py --data          # data; also with --write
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
DATA_NAMES = "tools/names/data_names.tsv"
REVIEWED = "tools/names/reviewed.tsv"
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
SCOPED = re.compile(r"[A-Za-z_]\w*(?:::~?[A-Za-z_]\w*)+")
UNNAMED = re.compile(r"fn_(?:0x)?[0-9A-F]{8}")
UNNAMED_DATA = re.compile(r"lbl_[0-9A-F]{8}")
PLACEHOLDER = {"function": UNNAMED, "object": UNNAMED_DATA}  # by the type in symbols.txt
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
        if not row["name"] or re.search(r"\s", row["name"]) or any(p.fullmatch(row["name"]) for p in PLACEHOLDER.values()):
            errors.append(where + "not a name")
        if row["address"] in seen:
            errors.append(where + "the address is listed twice")
        seen.add(row["address"])
    if errors:
        raise NameErrors("\n".join(errors))
    return rows


def read_reviewed(path):
    """Addresses that somebody looked at: {address: reason}. See the header of the file."""
    lines = path.read_text().splitlines() if path.is_file() else []
    rows = [line.split("\t") for line in lines if line and not line.startswith("#")]
    bad = [row for row in rows if len(row) != 2 or not re.fullmatch(r"0x[0-9A-F]{8}", row[0]) or not row[1].strip()]
    if bad:
        raise NameErrors("%s: every line needs an address and a reason: %s" % (path, bad[0]))
    return dict(rows)


def plain(name):
    """The C++ name of a free function in the PS2 spelling: `ENG_BeginRenderMode__Fv` -> `ENG_BeginRenderMode`."""
    m = re.fullmatch(r"([A-Za-z]\w*?)__F\w+", name)
    return m[1] if m else safe(name)


def safe(name):
    """The spelling for the source: the name itself, or `_` for each character C does not allow."""
    return re.sub(r"\W", "_", name)


def mangled(name):
    """True for a method in the PS2 spelling, which the compiler never makes itself. A correction can replace it."""
    klass, _ = mangle.split(name)
    return bool(klass)


def functions(symbols, kind="function"):
    """Map the address of each function, or of each object, to its name."""
    return {"0x" + m[2].upper(): m[1] for m in re.finditer(
        r"^(\S+) = \.\w+:0x([0-9A-Fa-f]{8});.*\btype:%s\b" % kind, symbols, re.M)}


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


def plan(rows, symbols, sources, fixups, limit=None, correct=False, reviewed=(), kind="function"):
    """Return {old name: new name} for the open rows, or raise NameErrors.

    `sources` are the texts of the source files.
    """
    current, placeholder = functions(symbols, kind), PLACEHOLDER[kind]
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
               if correct and current.get(r["address"], r["name"]) != r["name"]
               and (mangled(current[r["address"]]) or r["address"] in reviewed)}
    mapping, errors = {}, []
    for row in rows:
        address, name = row["address"], row["name"]
        old = current.get(address, "")
        where = "%s %s: " % (address, name)
        if address not in current:
            errors.append(where + "no %s at this address in symbols.txt" % kind)
        elif count[name] > 1 or spelled[safe(name)] > 1:
            errors.append(where + "used for more than one %s" % kind)
        elif old == name:
            continue
        elif len(re.findall("^" + re.escape(old) + " = ", symbols, re.M)) > 1:  # the replacement goes by name
            errors.append(where + "more than one %s has the old name %s: change symbols.txt by address first" % (kind, old))
        elif not placeholder.fullmatch(old) and not (
                correct and (IDENTIFIER.fullmatch(old) and (address in reviewed or mangled(old) and not paired[old])
                             or SCOPED.fullmatch(old) and address in reviewed)):
            errors.append(where + "symbols.txt already names it " + old)
        elif name in taken and name not in leaving:
            errors.append(where + "symbols.txt has this name at another address")
        elif paired[safe(name)] - {old}:
            errors.append(where + "sym_fixups.json uses the spelling for " + ", ".join(paired[safe(name)] - {old}))
        elif safe(name) in words and paired[safe(name)] != {old} and name not in leaving and address not in reviewed:
            errors.append(where + "the sources already use this name")
        else:
            mapping[old] = name
    if errors:
        raise NameErrors("\n".join(errors))
    return dict(list(mapping.items())[:limit])


def correct_text(text, mapping, is_source):
    """Replace old names that are ordinary words (`Exit`): not in comments, and in other files only in quotes.

    A comment that gives the address of a function is changed too (`// 0x800355B0 (84 bytes): Exit`).
    `mapping` is {old name: (new name, address)}.
    """
    count = 0
    spans = [m.span() for m in COMMENT.finditer(text)] if is_source else []

    def replace(m):
        nonlocal count
        if m[0] not in mapping:
            return m[0]
        name, address = mapping[m[0]]
        quoted = text[m.start() - 1:m.start()] in ('"', "`") and text[m.end():m.end() + 1] in ('"', "`")
        comment = next((text[a:b] for a, b in spans if a <= m.start() < b), None)
        if comment is not None and address.lower() not in comment.lower() or comment is None and not is_source and not quoted:
            return m[0]
        count += 1
        return safe(name) if quoted or comment is not None else plain(name)

    return TOKEN.sub(replace, text), count


def scoped_spellings(fixups, scoped):
    """Map the spelling that a source uses for an old `Class::Name` to the same spelling of the new name.

    `CLevel_AddMicrophone` -> `CLevel_SetCamera`. A pair with the compiler's own spelling (`SetCamera__6CLevelPv`) is not touched.
    """
    found = {}
    for entries in fixups.values():
        for source, target, *_ in entries:
            short = re.sub(r"\W+", "_", target)
            if target in scoped and source.endswith(short):
                klass, method = mangle.split(scoped[target])
                new = "_".join([re.sub(r"\W+", "_", mangle.readable(klass)), method.split("__")[0]]) if klass else plain(scoped[target])
                found[source] = source[:-len(short)] + new
    return found


def scoped_text(text, scoped, is_source):
    """Replace old `Class::Name` names: in a source only in the comment that gives the address, elsewhere everywhere.

    `scoped` is {old name: (new name, address)}.
    """
    count = 0
    spans = [m.span() for m in COMMENT.finditer(text)] if is_source else []

    def replace(m):
        nonlocal count
        if m[0] not in scoped:
            return m[0]
        name, address = scoped[m[0]]
        comment = next((text[a:b] for a, b in spans if a <= m.start() < b), "")
        if is_source and address.lower() not in comment.lower():
            return m[0]
        count += 1
        return name

    return SCOPED.sub(replace, text), count


def rename_text(text, mapping, spell=safe):
    count = 0

    def replace(m):
        nonlocal count
        if m[0] not in mapping:
            return m[0]
        count += 1
        return spell(mapping[m[0]])

    return TOKEN.sub(replace, text), count


def rename_fixups(fixups, mapping, uses, corrected=(), unread=()):
    """Return the new table: pairs point to the new names, and template names get their pairs.

    `unread` are names that no source has: only other data points to them, so they need no pair.
    """
    unseen = sorted(old for old, name in mapping.items() if safe(name) != name and not uses.get(old) and old not in unread)
    if unseen:
        raise NameErrors("no compiled object contains %s: build first" % ", ".join(unseen))
    table = {}
    for obj, entries in fixups.items():
        table[obj] = []
        for source, target, *flags in entries:
            stub = re.match(r"_GLOBAL_\.[ID]\.", source)  # named after the first symbol of the file
            first = source[stub.end():] if stub else source
            spelled = re.match(r"(\w+?)(__F\w+)$", first)  # what the compiler makes of a C++ declaration `void fn_80001234()`
            if first in mapping:
                new = plain(mapping[first]) if first in corrected else safe(mapping[first])
                source = (stub[0] if stub else "") + new
            elif spelled and spelled[1] in mapping and target == spelled[1]:
                new = mapping[spelled[1]]
                source = (stub[0] if stub else "") + (plain(new) if spelled[1] in corrected else safe(new)) + spelled[2]
            target = mapping.get(target, target)
            if source != target or flags:
                table[obj].append([source, target] + flags)
    for old in corrected:  # a C declaration has the short name, the symbol the full one
        name = mapping[old]
        for obj in sorted(uses.get(old, ())) if plain(name) != name else ():
            table.setdefault(obj, []).append([plain(name), name])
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


def run(root, rows, write=False, limit=None, exclude=(), correct=False, reviewed=(),
        kind="function"):
    """Rename in the tree at `root`. Return (names, files, replacements)."""
    skip = {root / e for e in exclude}
    sources = {p: read(p) for p in sorted((root / "src").rglob("*")) if p.suffix in SUFFIXES and p not in skip}
    symbols = read(root / SYMBOLS)
    fixups = json.loads(read(root / FIXUPS))
    mapping = plan(rows, symbols, sources.values(), fixups, limit, correct, reviewed, kind)
    at = {name: address for address, name in functions(symbols, kind).items()}
    scoped = {old: (name, at[old]) for old, name in mapping.items() if SCOPED.fullmatch(old)}
    corrected = {old: (name, at[old]) for old, name in mapping.items()
                 if not PLACEHOLDER[kind].fullmatch(old) and not mangled(old) and old not in scoped}
    direct = {old: name for old, name in mapping.items() if old not in corrected and old not in scoped}
    spellings = scoped_spellings(fixups, {old: name for old, (name, _) in scoped.items()})
    words = {w for text in sources.values() for w in IDENTIFIER.findall(COMMENT.sub(" ", text))}
    used = sorted({new for old, new in spellings.items() if new != old and new in words})  # the same spelling is no clash
    if used:
        raise NameErrors("the sources already use the spelling " + ", ".join(used))
    uses = object_symbols(root, set(mapping)) if mapping else {}
    texts = dict(sources)
    texts.update({root / f: read(root / f) for f in OTHER_FILES})
    changed, total = {}, 0
    for path, text in texts.items():
        new, more = correct_text(text, corrected, path in sources) if corrected else (text, 0)
        new, count = rename_text(new, {**direct, **spellings})
        if scoped:
            new, again = scoped_text(new, scoped, path in sources)
            more += again
        if count + more:
            changed[path], total = new, total + count + more
    # symbols.txt has the full name, also when it is not a C identifier.
    new, count = rename_text(symbols, mapping, spell=str)
    if scoped:
        new, more = scoped_text(new, scoped, False)
        count += more
    if count:
        changed[root / SYMBOLS], total = new, total + count
    unread = set(mapping) - {w for text in sources.values() for w in TOKEN.findall(text)} if kind == "object" else ()
    fixups_now = {obj: [[spellings.get(e[0], e[0])] + e[1:] for e in entries] for obj, entries in fixups.items()}
    table = rename_fixups(fixups_now, mapping, uses, corrected, unread)
    if table != fixups:
        changed[root / FIXUPS] = json.dumps(table, indent=1) + "\n"
    if write:
        for path, text in changed.items():
            path.write_bytes(text.encode("utf-8", "surrogateescape"))
    return mapping, changed, total


def retract(root, rows, reviewed, write=False, kind="function"):
    """Give wrong names their address back. Return (names, changed files)."""
    symbols, fixups = read(root / SYMBOLS), json.loads(read(root / FIXUPS))
    current, stem = functions(symbols, kind), {"function": "fn_", "object": "lbl_"}[kind]
    back = {}
    for row in rows:
        old = current.get(row["address"])
        if old and row["address"] in reviewed and old != row["name"] and not PLACEHOLDER[kind].fullmatch(old):
            back[old] = stem + row["address"][2:]
    spelled = {safe(old): new for old, new in back.items()}
    if len(spelled) != len(back):
        raise NameErrors("two of the names have the same spelling")
    for entries in fixups.values():
        for entry in entries:
            if entry[0] in spelled and entry[1] not in back:
                raise NameErrors("sym_fixups.json also uses the spelling %s for %s" % (entry[0], entry[1]))
    changed = {}
    for path in [p for p in sorted((root / "src").rglob("*")) if p.suffix in SUFFIXES] + [root / f for f in OTHER_FILES]:
        text = read(path)
        new = TOKEN.sub(lambda m: spelled.get(m[0], m[0]), text)
        if new != text:
            changed[path] = new
    new = re.sub(r"^(\S+)(?= = )", lambda m: back.get(m[1], m[1]), symbols, flags=re.M)
    if new != symbols:
        changed[root / SYMBOLS] = new
    table = {}
    for obj, entries in fixups.items():
        kept = []
        for entry in entries:
            entry = [spelled.get(entry[0], entry[0]), back.get(entry[1], entry[1])] + entry[2:]
            if entry[0] != entry[1] or len(entry) > 2:
                kept.append(entry)
        table[obj] = kept
    if table != fixups:
        changed[root / FIXUPS] = json.dumps(table, indent=1) + "\n"
    if write:
        for path, text in changed.items():
            path.write_bytes(text.encode("utf-8", "surrogateescape"))
    return back, changed


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--write", action="store_true", help="change the files (default: dry run)")
    ap.add_argument("--limit", type=int, help="rename only the first N open rows")
    ap.add_argument("--correct", action="store_true", help="also replace a method name that symbols.txt has now by the one in the table")
    ap.add_argument("--retract", action="store_true", help="take wrong names of reviewed rows back to the address")
    ap.add_argument("--data", action="store_true", help="rename data instead of functions")
    ap.add_argument("--exclude", action="append", default=[], metavar="FILE", help="source file to leave alone")
    ap.add_argument("--reviewed", type=Path, help="addresses that may have a name that the sources use already, or replace any old name; default: " + REVIEWED)
    ap.add_argument("--root", type=Path, default=ROOT)
    ap.add_argument("--table", type=Path, help="default: %s, or %s with --data" % (NAMES, DATA_NAMES))
    a = ap.parse_args()
    root = a.root.resolve()
    try:
        rows = read_names(a.table or root / (DATA_NAMES if a.data else NAMES))
        if a.retract:
            back, changed = retract(root, rows, read_reviewed(a.reviewed or root / REVIEWED), a.write, "object" if a.data else "function")
            print("%s%d names taken back in %d files" % ("" if a.write else "dry run: ", len(back), len(changed)))
            return 0
        mapping, changed, total = run(root, rows, a.write, a.limit, a.exclude, a.correct,
                                      read_reviewed(a.reviewed or root / REVIEWED),
                                      "object" if a.data else "function")
    except NameErrors as error:
        print("%s\nnothing was changed" % error, file=sys.stderr)
        return 1
    print("%s%d %s, %d replacements in %d files"
          % ("" if a.write else "dry run: ", len(mapping), "objects" if a.data else "functions", total, len(changed)))
    if a.write and not a.data:  # the sources mark inferred names of functions only
        import mark_inferred  # it imports this module
        marked, lost = mark_inferred.run(root, write=True)
        print("comments of inferred names updated in %d files" % len(marked))
        for name in lost:
            print("no single definition found for the comment of " + name)
        return 1 if lost else 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
