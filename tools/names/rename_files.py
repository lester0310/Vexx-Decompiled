#!/usr/bin/env python3
"""Give whole source files the name of the original file. Input: the rows of source_files.tsv with the action "rename".

    python3 tools/names/rename_files.py            # dry run: what would change
    python3 tools/names/rename_files.py --write    # do it; then build and run all checks

It moves src/game/<old>.cpp, renames the unit in splits.txt, configure.py and sym_fixups.json, moves the folder of its notes, and
changes the places that name the file (AGENTS.md, README.md, docs, tools, tests). The code does not change. A name from the
class of the file is a guess: the source then gets the comment "INFERRED: the file name, from the class".
Not renamed: files of one platform (they keep their GC_ name or our name), names that are not known, and the rows in KEEP.
"""
import argparse
import csv
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
TABLE = ROOT / "tools/names/source_files.tsv"
KEEP = {"ParticleRenderHelper.cpp"}                 # nothing in the file supports the name
OTHER = {"PS2_Draw.cpp": "GC_Draw.cpp"}             # as in GC_Engine, GC_VRAM: the GameCube version of a PS2_ file
MARK = "// INFERRED: the file name, from the class.\n"


def plan(rows, files):
    """Pairs (row, old, new) without the extension; stops when a name is taken."""
    lower = {name.lower(): name for name in files}
    out = []
    for row in rows:
        new, old = OTHER.get(row["file"], row["file"]), row["our_units"]
        if row["action"] != "rename" or row["evidence"] in ("platform", "none") or row["file"] in KEEP or " " in old:
            continue
        if not re.fullmatch(r"[A-Za-z]\w*\.cpp", new):
            raise SystemExit(f"{new}: no file name")
        if old not in files:
            raise SystemExit(f"{old}: not in src/game")
        if new.lower() != old.lower() and new.lower() in lower:
            raise SystemExit(f"{new}: {lower[new.lower()]} exists")
        out.append((row, old[:-4], new[:-4]))
    if len({new.lower() for _, _, new in out}) != len(out):
        raise SystemExit("two files would get the same name")
    return out


def replace_all(text, names, form):
    """Replace form.format(old) by form.format(new) for all names in one pass."""
    before, after = form.split("{}")
    pattern = re.compile(re.escape(before) + r"(" + "|".join(sorted(map(re.escape, names), key=len, reverse=True)) + r")" + re.escape(after))
    return pattern.subn(lambda m: before + names[m[1]] + after, text)


def mark(text):
    """Put the INFERRED comment behind the first comment line, once."""
    if "INFERRED: the file name" in text:
        return text
    first, newline, rest = text.partition("\n")
    return first + newline + MARK + rest if first.startswith("//") else MARK + text


def move(old, new):
    """git mv in two steps, because a Mac does not see a change of case."""
    between = old.with_name("moving_" + old.name)
    subprocess.run(["git", "mv", str(old), str(between)], cwd=ROOT, check=True)
    subprocess.run(["git", "mv", str(between), str(new)], cwd=ROOT, check=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--write", action="store_true")
    write = parser.parse_args().write
    with open(TABLE, newline="") as f:
        rows = list(csv.DictReader(f, delimiter="\t"))
    source = ROOT / "src/game"
    todo = plan(rows, {p.name for p in source.iterdir()})
    names = {old: new for _, old, new in todo if old != new}
    changed = {}

    def edit(path, forms):
        text = path.read_text(encoding="utf-8")
        total = 0
        for form in forms:
            text, count = replace_all(text, names, form)
            total += count
        if total:
            changed[path] = text
            print(f"{total:4} {path.relative_to(ROOT)}")

    edit(ROOT / "config/GJXP51/splits.txt", ["\ngame/{}.cpp:"])
    edit(ROOT / "configure.py", ['"game/{}.cpp"'])
    edit(ROOT / "AGENTS.md", ["`{}` alone", "src/game/{}.cpp", "`{}.cpp`"])
    for path in [ROOT / "README.md", *sorted((ROOT / "docs").glob("*.md"))]:
        edit(path, ["`{}`", "src/game/{}.cpp", "`{}.cpp`", "`game/{}`"])
    for path in [*sorted((ROOT / "tools").glob("*.py")), *sorted((ROOT / "tests").glob("*.py"))]:
        if path.name == "test_rename_files.py":
            continue
        edit(path, ["src/game/{}.cpp", '"game/{}"', '"game/{}.cpp"'])
    fixups = ROOT / "tools/sym_fixups.json"
    table = json.loads(fixups.read_text())
    table = {(names.get(k[:-2], k[:-2]) + ".o" if k.endswith(".o") else k): v for k, v in table.items()}
    notes = ROOT / "analysis-notes/units"
    folders = [(old, new) for old, new in names.items()
               if (notes / old.lower()).is_dir() and old.lower() != new.lower() and not (notes / new.lower()).exists()]
    print(f"{len(names)} files, {len(folders)} folders of notes, {len(todo) - len(names)} have their name already")
    if not write:
        for old, new in names.items():
            print(f"  {old}.cpp -> {new}.cpp")
        return 0
    for path, text in changed.items():
        path.write_text(text, encoding="utf-8")
    fixups.write_text(json.dumps(table, indent=1) + "\n")
    for row, old, new in todo:
        path = source / f"{new}.cpp"
        if old != new:
            move(source / f"{old}.cpp", path)
        if row["evidence"] == "class":
            path.write_text(mark(path.read_text(encoding="utf-8")), encoding="utf-8")
        row["file"], row["our_units"], row["action"] = new + ".cpp", new + ".cpp", "done"
    for old, new in folders:
        subprocess.run(["git", "mv", str(notes / old.lower()), str(notes / new.lower())], cwd=ROOT, check=True)
        index = notes / new.lower() / "index.md"
        if index.is_file():
            text = index.read_text(encoding="utf-8").rstrip("\n")
            index.write_text(text + f"\n\nThe source file was `{old}.cpp` until 2026-12-26; it is `{new}.cpp` now.\n", encoding="utf-8")
    with open(TABLE, "w", newline="") as f:
        out = csv.DictWriter(f, rows[0].keys(), delimiter="\t", lineterminator="\n")
        out.writeheader()
        out.writerows(rows)
    return 0


if __name__ == "__main__":
    sys.exit(main())
