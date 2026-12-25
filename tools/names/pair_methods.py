#!/usr/bin/env python3
"""Pair the C++ names of units that use shared classes with their retail symbols.

A method `void CActor::SetPosition(const vector3&)` compiles to `SetPosition__6CActorRC7vector3`, while symbols.txt has
the spelling of the PS2 build, `SetPosition__6CActorFRC7vector3`. This tool compiles each unit without fixups, looks up every
name that is not a retail symbol, and writes the pairs to tools/sym_fixups.json. Pairs that a unit no longer needs are removed.

usage: tools/names/pair_methods.py [--check] UNIT...      (UNIT: the name of a file in src/game without its extension)

--check only reports. Exit status 1: a name without a retail symbol, or a compile error.
"""
import argparse
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/names"))
import mangle  # noqa: E402

TABLE = ROOT / "tools/sym_fixups.json"
SYMBOLS = ROOT / "config/GJXP51/symbols.txt"
NM = ROOT / "build/binutils/powerpc-eabi-nm"


def retail_names():
    """Map each name to the spelling in the objects: dtk adds the address to a local symbol."""
    names = {}
    for m in re.finditer(r"^(\S+) = \S+?:0x([0-9A-Fa-f]{8});(.*)$", SYMBOLS.read_text(), re.M):
        names[m[1]] = "%s_%s" % (m[1], m[2].upper()) if "scope:local" in m[3] else m[1]
    return names


def retail_name(name, retail):
    """The retail symbol for a name of the compiler, or None."""
    found = find_name(name, retail)
    return found and retail[found]


# operator new and new[] of the compiler. Its operator delete has the same name in retail.
BUILTINS = {"__builtin_new": "__nw__FUi", "__builtin_vec_new": "__nwa__FUiPCci"}


def find_name(name, retail):
    if BUILTINS.get(name) in retail:
        return BUILTINS[name]
    m = re.match(r"(fn_[0-9A-F]{8})__", name)
    if m and m[1] in retail:
        return m[1]
    m = re.match(r"_(\d+)([A-Za-z_]\w*)\.(\w+)$", name)  # a static member: _6CActor.m_ZeroVector
    if m and "%s__%s%s" % (m[3], m[1], m[2]) in retail:
        return "%s__%s%s" % (m[3], m[1], m[2])
    try:
        converted = mangle.convert(name)
        if converted in retail:
            return converted
    except mangle.Unsupported:
        pass
    m = re.match(r"([A-Za-z]\w*?)__C?(\d+)(\w+)$", name)  # an inferred name: CActor::SetRotation
    if m:
        plain = "%s::%s" % (m[3][:int(m[2])], m[1])
        if plain in retail:
            return plain
        if m[1] in retail:  # a name without its class: AddAssociatesIntermediate
            return m[1]
    return None


def compile_plain(unit, folder):
    """Compile the unit without fixups: the wrapper finds no entry for the other object name."""
    target = "build/GJXP51/src/game/%s.o" % unit
    out = subprocess.run(["ninja", "-t", "commands", target], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    command = out.splitlines()[-1].split(" && ")[0].replace(" -MMD", "")
    plain = Path(folder) / ("plain_%s.o" % unit)
    done = subprocess.run(command.replace("-o " + target, "-o %s" % plain), cwd=ROOT, shell=True, capture_output=True, text=True)
    if done.returncode or not plain.exists():
        raise RuntimeError(done.stdout + done.stderr)
    return plain


def symbols_of(obj):
    out = subprocess.run([str(NM), str(obj)], capture_output=True, text=True, check=True).stdout
    return {line.split()[-1]: line.split()[-2] for line in out.splitlines() if len(line.split()) >= 2}


def pairs_for(names, old_pairs, retail):
    """Return the new pairs of a unit and the names without a retail symbol."""
    kept = [p for p in old_pairs if p[0] in names or len(p) > 2]
    known = {p[0] for p in kept}
    missing = []
    for name in sorted(names):
        if retail.get(name) == name or name in retail.values() or name in known or "__" not in name and "." not in name:
            continue
        found = retail_name(name, retail)
        if found:
            kept.append([name, found])
        elif names[name] in "UT":
            missing.append(name)
    return kept, missing


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--check", action="store_true")
    parser.add_argument("units", nargs="+")
    args = parser.parse_args()
    table = json.loads(TABLE.read_text())
    before = json.dumps(table)
    retail, status = retail_names(), 0
    with tempfile.TemporaryDirectory() as folder:
        for unit in args.units:
            try:
                names = symbols_of(compile_plain(unit, folder))
            except RuntimeError as error:
                print("%s: does not compile\n%s" % (unit, error))
                status = 1
                continue
            key = unit + ".o"
            pairs, missing = pairs_for(names, table.get(key, []), retail)
            for name in missing:
                print("%s: no retail symbol for %s" % (unit, name))
                status = 1
            if pairs:
                table[key] = pairs
            else:
                table.pop(key, None)
            print("%s: %d pairs" % (unit, len(pairs)))
    if not args.check and json.dumps(table) != before:
        TABLE.write_text(json.dumps(table, indent=1) + "\n")
    return status


if __name__ == "__main__":
    sys.exit(main())
