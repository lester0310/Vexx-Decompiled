#!/usr/bin/env python3
"""Disassemble one function of the PS2 build (R5900, CodeWarrior) to compare its structure with GameCube code.

The output covers the integer and scalar float instructions that game code uses; others print as `.word`.

usage: tools/names/ps2_disasm.py <mangled name or part of it> [--elf PATH] [--funcs PATH]
"""

import argparse
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent.parent
REGS = ("zero at v0 v1 a0 a1 a2 a3 t0 t1 t2 t3 t4 t5 t6 t7 "
        "s0 s1 s2 s3 s4 s5 s6 s7 t8 t9 k0 k1 gp sp fp ra").split()
SPECIAL = {0x00: "sll", 0x02: "srl", 0x03: "sra", 0x04: "sllv", 0x06: "srlv", 0x08: "jr", 0x09: "jalr",
           0x10: "mfhi", 0x12: "mflo", 0x18: "mult", 0x1A: "div", 0x21: "addu", 0x23: "subu", 0x24: "and",
           0x25: "or", 0x26: "xor", 0x27: "nor", 0x2A: "slt", 0x2B: "sltu", 0x2D: "daddu", 0x38: "dsll",
           0x3A: "dsrl", 0x3C: "dsll32", 0x3E: "dsrl32", 0x3F: "dsra32"}
SHIFTS = {0x00, 0x02, 0x03, 0x38, 0x3A, 0x3C, 0x3E, 0x3F}
IMMEDIATE = {0x08: "addi", 0x09: "addiu", 0x0A: "slti", 0x0B: "sltiu", 0x0C: "andi", 0x0D: "ori",
             0x0E: "xori", 0x19: "daddiu"}
MEMORY = {0x20: "lb", 0x21: "lh", 0x23: "lw", 0x24: "lbu", 0x25: "lhu", 0x28: "sb", 0x29: "sh", 0x2B: "sw",
          0x37: "ld", 0x3F: "sd", 0x1E: "lq", 0x1F: "sq"}
BRANCH = {0x04: "beq", 0x05: "bne", 0x06: "blez", 0x07: "bgtz", 0x14: "beql", 0x15: "bnel"}
REGIMM = {0: "bltz", 1: "bgez", 2: "bltzl", 3: "bgezl"}
FLOAT = {0x00: "add.s", 0x01: "sub.s", 0x02: "mul.s", 0x03: "div.s", 0x04: "sqrt.s", 0x05: "abs.s",
         0x06: "mov.s", 0x07: "neg.s", 0x18: "adda.s", 0x1A: "mula.s", 0x1C: "madd.s", 0x1D: "msub.s",
         0x24: "cvt.w.s", 0x28: "max.s", 0x29: "min.s", 0x30: "c.f.s", 0x32: "c.eq.s", 0x34: "c.lt.s",
         0x36: "c.le.s"}
FLOAT_UNARY = {0x04, 0x05, 0x06, 0x07, 0x24}


def disassemble(address, word, names):
    """Return the text of one instruction."""
    if word == 0:
        return "nop"
    op, rs, rt = word >> 26, (word >> 21) & 31, (word >> 16) & 31
    rd, sa, fn = (word >> 11) & 31, (word >> 6) & 31, word & 63
    raw = word & 0xFFFF
    imm = raw - 0x10000 if raw & 0x8000 else raw
    target = address + 4 + imm * 4
    if op == 0 and fn in SPECIAL:
        if fn == 0x08:
            return f"jr {REGS[rs]}"
        if fn == 0x09:
            return f"jalr {REGS[rs]}"
        if fn in SHIFTS:
            return f"{SPECIAL[fn]} {REGS[rd]},{REGS[rt]},{sa}"
        return f"{SPECIAL[fn]} {REGS[rd]},{REGS[rs]},{REGS[rt]}"
    if op in (2, 3):
        to = (address & 0xF0000000) | (word & 0x3FFFFFF) << 2
        return f"{'j' if op == 2 else 'jal'} {names.get(to, hex(to))}"
    if op in BRANCH:
        return f"{BRANCH[op]} {REGS[rs]},{REGS[rt]},{target:#x}"
    if op == 1 and rt in REGIMM:
        return f"{REGIMM[rt]} {REGS[rs]},{target:#x}"
    if op == 0x0F:
        return f"lui {REGS[rt]},{raw:#x}"
    if op == 0x11:
        if rs == 0:
            return f"mfc1 {REGS[rt]},f{rd}"
        if rs == 4:
            return f"mtc1 {REGS[rt]},f{rd}"
        if rs == 8:
            return f"bc1{'t' if rt & 1 else 'f'}{'l' if rt & 2 else ''} {target:#x}"
        if rs == 0x14 and fn == 0x20:
            return f"cvt.s.w f{sa},f{rd}"
        if rs == 0x10 and fn in FLOAT:
            if fn >= 0x30:
                return f"{FLOAT[fn]} f{rd},f{rt}"
            return f"{FLOAT[fn]} f{sa},f{rd}" + ("" if fn in FLOAT_UNARY else f",f{rt}")
    if op in (0x31, 0x39):
        return f"{'lwc1' if op == 0x31 else 'swc1'} f{rt},{imm}({REGS[rs]})"
    if op in MEMORY:
        return f"{MEMORY[op]} {REGS[rt]},{imm}({REGS[rs]})"
    if op in IMMEDIATE:
        return f"{IMMEDIATE[op]} {REGS[rt]},{REGS[rs]},{imm}"
    return f".word {word:#010x}"


def load_functions(path):
    """Return [(address, size, name)] from the PS2 function table."""
    rows = []
    for line in path.read_text().splitlines()[1:]:
        fields = line.split("\t")
        if len(fields) >= 4:
            rows.append((int(fields[0], 16), int(fields[1]), fields[3].strip()))
    return rows


def segments(image):
    """Return the loadable segments as (address, file offset, size)."""
    start, = struct.unpack_from("<I", image, 28)
    count, = struct.unpack_from("<H", image, 44)
    out = []
    for i in range(count):
        kind, offset, address, _, size = struct.unpack_from("<5I", image, start + 32 * i)
        if kind == 1:
            out.append((address, offset, size))
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("name")
    parser.add_argument("--elf", type=Path, default=ROOT / "tools/ref/vexx_ps2/XXXX_123.45_PS2")
    parser.add_argument("--funcs", type=Path, default=ROOT / "analysis-notes/runs/root-data/vexx_ps2_funcs.tsv")
    args = parser.parse_args()
    functions = load_functions(args.funcs)
    names = {address: name for address, _, name in functions}
    wanted = [f for f in functions if f[2] == args.name] or [f for f in functions if args.name in f[2]]
    if not wanted:
        raise SystemExit(f"no PS2 function matches {args.name}")
    image = args.elf.read_bytes()
    loads = segments(image)
    for address, size, name in wanted:
        print(f"{name}  {address:#x}  {size} bytes")
        for at in range(address, address + size, 4):
            for base, offset, length in loads:
                if base <= at < base + length:
                    word, = struct.unpack_from("<I", image, offset + at - base)
                    print(f"  {at:x}: {disassemble(at, word, names)}")
                    break


if __name__ == "__main__":
    main()
