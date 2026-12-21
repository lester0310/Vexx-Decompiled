#!/usr/bin/env python3
"""List functions that match retail except for compiler-pooled literals.

Usage:
  python3 tools/diff/check_literal_pool.py game/<unit>
  python3 tools/diff/check_literal_pool.py <target.o> <compiled.o>

verify_unit.py is the authoritative gate. It fails a function that uses a C++
float literal until the unit owns a byte-identical .rodata section. This tool
applies the same instruction comparison, then accepts a remaining word only if
  * the compiled word refers to .rodata+offset and retail to a named symbol,
  * opcode, registers and relocation type agree, and
  * the literal's bytes equal the bytes at the retail symbol in main.dol.
A function listed here is NOT a verified match; do not add it to the matched
count until verify_unit.py passes it.
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import verify_unit as vu  # noqa: E402

LOAD_SIZES = {48: 4, 50: 8}  # lfs, lfd


def load_dol(path):
    data = path.read_bytes()
    segments = []
    for i in range(18):
        offset, address, size = (
            struct.unpack_from(">I", data, base + i * 4)[0] for base in (0, 0x48, 0x90))
        if size:
            segments.append((address, size, offset))
    return data, segments


def read_dol(dol, address, size):
    data, segments = dol
    for start, length, offset in segments:
        if start <= address and address + size <= start + length:
            at = offset + address - start
            return data[at:at + size]
    return None


def literal_word_matches(diff, rodata, symbols, dol):
    _, target_word, compiled_word, target_reloc, compiled_reloc = diff
    if not target_reloc or not compiled_reloc or target_reloc[0] != compiled_reloc[0]:
        return False
    if target_word >> 16 != compiled_word >> 16:
        return False
    match = re.fullmatch(r"\.rodata(?:\+0x([0-9a-fA-F]+))?", compiled_reloc[1])
    if not match or target_reloc[1] not in symbols:
        return False
    if target_reloc[0] == "R_PPC_ADDR16_HA":
        size = 4
    elif target_reloc[0] == "R_PPC_ADDR16_LO":
        size = LOAD_SIZES.get(target_word >> 26)
    else:
        return False
    offset = int(match.group(1) or "0", 16)
    if size is None or offset + size > len(rodata):
        return False
    return rodata[offset:offset + size] == read_dol(dol, symbols[target_reloc[1]], size)


def compare(target, compiled):
    tb, cb = vu.read_section(target, ".text"), vu.read_section(compiled, ".text")
    # objdump reports ADDR16 relocations at word + 2; key them by word.
    trel = vu.read_relocs(target)
    crel = vu.read_relocs(compiled)
    tword = {k & ~3: v for k, v in trel.items()}
    cword = {k & ~3: v for k, v in crel.items()}
    rodata = vu.read_section(compiled, ".rodata")
    symbols, dol = vu.get_global_symbols(), load_dol(ROOT / "build/GJXP51/main.dol")
    tsyms, csyms = vu.text_symbols(target), vu.text_symbols(compiled)
    tends = [v for v, _ in tsyms[1:]] + [len(tb)]
    cends = [v for v, _ in csyms[1:]] + [len(cb)]
    toff, coff = ({n: v for v, n in s} for s in (tsyms, csyms))
    strict, literal, other = [], [], []
    if len(tsyms) != len(csyms):
        raise SystemExit("symbol count differs: target=%d compiled=%d" % (len(tsyms), len(csyms)))
    for (tv, name), (cv, _), tend, cend in zip(tsyms, csyms, tends, cends):
        size = tend - tv
        if size != cend - cv:
            other.append(name)
            continue
        _, diffs = vu.compare_function(tb, cb, trel, crel, tv, cv, size, coff, toff)
        diffs = [(at, tw, cw, tword.get(at), cword.get(at - tv + cv))
                 for at, tw, cw, _, _ in diffs]
        if not diffs:
            strict.append(name)
        elif all(literal_word_matches(d, rodata, symbols, dol) for d in diffs):
            literal.append(name)
        else:
            other.append(name)
    return strict, literal, other


def main():
    if len(sys.argv) == 2:
        unit = sys.argv[1]
        target = ROOT / "build/GJXP51/obj" / (unit + ".o")
        compiled = ROOT / "build/GJXP51/src" / (unit + ".o")
    elif len(sys.argv) == 3:
        target, compiled = map(Path, sys.argv[1:])
    else:
        raise SystemExit(__doc__)
    strict, literal, other = compare(target, compiled)
    for name in literal:
        print("LITERAL-ONLY", name)
    print("strict %d, literal-only %d, other %d" % (len(strict), len(literal), len(other)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
