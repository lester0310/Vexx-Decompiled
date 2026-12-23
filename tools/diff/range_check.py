#!/usr/bin/env python3
"""Compare a source that is not split yet with the retail object of the suite that holds its functions.

Large suites are recovered one original file at a time. Until such a file has its own entry in splits.txt and configure.py,
verify_unit.py cannot check it. This tool compiles the file with the compile line of the suite (from ninja), applies the
renames for its object in tools/sym_fixups.json, and compares each function by name with the retail suite object.

usage: python3 tools/diff/range_check.py <suite> <source> [extra compiler flags]
  e.g. python3 tools/diff/range_check.py scene_level_management_suite src/game/history.cpp -mps-float

EXACT  every word and relocation is equal (the rules of tools/verify_unit.py)
CONST  equal, but constants are addressed through this object's own .rodata. Their values are compared with the retail
       image. A real split should make these exact
FAIL   words equal / words in retail, or the sizes in bytes when they differ

The result is a progress measure. A unit is matched only when it is split and passes all gates in AGENTS.md.
The exit status is 0 when no function fails.
"""
import argparse
import shlex
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import symfix
import verify_unit as v

# Bytes that a load reads, by primary opcode.
LOAD_SIZES = {32: 4, 33: 4, 34: 1, 35: 1, 40: 2, 41: 2, 42: 2, 43: 2, 48: 4, 49: 4, 50: 8, 51: 8}


def compile_line(command, suite, source, output, extra):
    """Turn the ninja command of the suite into one that compiles `source` to `output`."""
    words = shlex.split(command.split(" && ")[0])
    old_source, old_output = f"src/game/{suite}.cpp", f"build/GJXP51/src/game/{suite}.o"
    if old_source not in words or old_output not in words:
        raise ValueError(f"unexpected compile line for {suite}: {command}")
    words = [source if w == old_source else output if w == old_output else w for w in words if w != "-MMD"]
    at = words.index("-c")
    return words[:at] + [f for f in extra if f not in words] + words[at:]


def same_constant(word, ours, offset, retail, address):
    """Compare the constant that the instruction `word` reads. `retail(address, size)` returns bytes of the retail image."""
    size = LOAD_SIZES.get(word >> 26)
    if size is None:  # an address: compare up to the end of the string
        size = ours.find(b"\0", offset) + 1 - offset
        if size <= 0:
            return False
    ours = ours[offset:offset + size]
    try:
        return len(ours) == size and ours == retail(address, size)
    except ValueError:
        return False


def split_reference(name):
    """`symbol+0x10` -> (`symbol`, 16)"""
    symbol, _, addend = name.partition("+")
    return symbol, int(addend or "0", 16)


class Checker:
    def __init__(self, target, compiled):
        self.tb, self.cb = v.read_section(target, ".text"), v.read_section(compiled, ".text")
        self.trel, self.crel = v.read_relocs(target), v.read_relocs(compiled)
        self.ts, self.cs = v.text_symbols(target), v.text_symbols(compiled)
        self.toff, self.coff = {n: a for a, n in self.ts}, {n: a for a, n in self.cs}
        self.owned, self.places = v.matching_owned_rodata(target, compiled), v.matching_data_places(target, compiled)
        self.rodata = v.read_section(compiled, ".rodata")
        self.addresses, dol = v.get_global_symbols(), symfix.DOL.read_bytes()
        self.retail = lambda address, size: symfix.dol_bytes(dol, address, size)

    @staticmethod
    def size(symbols, start, text):
        return min([a for a, _ in symbols if a > start] or [len(text)]) - start

    def only_constant(self, to, co, tw, cw):
        """True if the words at `to` and `co` differ only in where the same constant is. ADDR16 relocations are at +2."""
        tre, cre = self.trel.get(to + 2), self.crel.get(co + 2)
        if not (tre and cre and tre[0] == cre[0] and cre[0].startswith("R_PPC_ADDR16") and cre[1].startswith(".rodata")):
            return False
        if tw >> 16 != cw >> 16:
            return False
        if cre[0].endswith("_HA"):
            return True  # the matching _LO word is checked with its value
        symbol, addend = split_reference(tre[1])
        if symbol not in self.addresses:
            return False
        return same_constant(cw, self.rodata, split_reference(cre[1])[1], self.retail, self.addresses[symbol] + addend)

    def compare(self, name):
        """Return (state, text) for one function."""
        t, c = self.toff[name], self.coff[name]
        size, ours = self.size(self.ts, t, self.tb), self.size(self.cs, c, self.cb)
        if size != ours:
            return "FAIL", f"size {ours}/{size}"
        matched, diffs = v.compare_function(self.tb, self.cb, self.trel, self.crel, t, c, size, self.coff, self.toff,
                                            self.owned, self.places)
        text = f"{matched}/{size // 4}"
        if not diffs:
            return "EXACT", text
        if all(self.only_constant(to, to - t + c, tw, cw) for to, tw, cw, _, _ in diffs):
            return "CONST", text
        return "FAIL", text


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("suite", help="name of the suite in the build, without path or extension")
    ap.add_argument("source", help="the new source, relative to the project root")
    args, extra = ap.parse_known_args()

    target = ROOT / f"build/GJXP51/obj/game/{args.suite}.o"
    if not target.exists():
        sys.exit(f"no retail object {target}")
    output = f"build/GJXP51/range/{Path(args.source).stem}.o"
    (ROOT / output).parent.mkdir(exist_ok=True)
    (ROOT / output).unlink(missing_ok=True)
    command = subprocess.run(["ninja", "-t", "commands", f"build/GJXP51/src/game/{args.suite}.o"], cwd=ROOT,
                             capture_output=True, text=True, check=True).stdout.strip().splitlines()[-1]
    run = subprocess.run(compile_line(command, args.suite, args.source, output, extra), cwd=ROOT, capture_output=True,
                         text=True, timeout=120)
    if run.returncode or not (ROOT / output).exists():
        sys.exit(f"{run.stdout}{run.stderr}compile failed")

    checker, count, last, unknown = Checker(target, ROOT / output), {"EXACT": 0, "CONST": 0, "FAIL": 0}, -1, []
    for _, name in checker.cs:
        if name not in checker.toff:
            unknown.append(name)
            continue
        state, text = checker.compare(name)
        order = "" if checker.toff[name] > last else "  (out of retail order)"
        last = checker.toff[name]
        count[state] += 1
        print(f"{state:5} {name} {text}{order}")
    print("TOTAL", " ".join(f"{state}={n}" for state, n in count.items()))
    if unknown:
        print("not in the suite (rename, inline or remove):", ", ".join(unknown))
    return 1 if count["FAIL"] else 0


if __name__ == "__main__":
    sys.exit(main())
