#!/usr/bin/env python3
"""
Dump target stubs (symbols, rodata table, disassembly, current source, diffs)
into a structured Markdown bundle file.
Usage:
    python3 tools/diff/dump_stub_bundle.py <output_file.md> <unit1> [unit2 ...]
"""

import sys
import os
import re
import struct
import subprocess

def run_cmd(cmd):
    res = subprocess.run(cmd, capture_output=True, text=True)
    return res.stdout

def get_dol_header(dol_path):
    with open(dol_path, "rb") as f:
        data = f.read(0x100)
    text_offsets = struct.unpack(">7I", data[0:0x1C])
    data_offsets = struct.unpack(">11I", data[0x1C:0x48])
    text_addrs = struct.unpack(">7I", data[0x48:0x64])
    data_addrs = struct.unpack(">11I", data[0x64:0x90])
    text_sizes = struct.unpack(">7I", data[0x90:0xAC])
    data_sizes = struct.unpack(">11I", data[0xAC:0xD8])
    
    sections = []
    for off, addr, sz in zip(text_offsets, text_addrs, text_sizes):
        if sz > 0:
            sections.append((off, addr, sz))
    for off, addr, sz in zip(data_offsets, data_addrs, data_sizes):
        if sz > 0:
            sections.append((off, addr, sz))
    return sections

def read_dol_bytes(dol_path, sections, addr, length):
    for off, s_addr, sz in sections:
        if s_addr <= addr < s_addr + sz:
            delta = addr - s_addr
            with open(dol_path, "rb") as f:
                f.seek(off + delta)
                return f.read(length)
    return None

def resolve_rodata_floats(dol_path, sections, symbols):
    lines = []
    for sym in sorted(symbols):
        m = re.match(r"lbl_([0-9A-Fa-f]{8})$", sym)
        if m:
            addr = int(m.group(1), 16)
            b = read_dol_bytes(dol_path, sections, addr, 8)
            if b and len(b) >= 4:
                val_f = struct.unpack(">f", b[:4])[0]
                val_d = struct.unpack(">d", b)[0]
                lines.append(f"- `{sym}` (`0x{addr:08X}`): `float = {val_f:g}` | `double = {val_d:g}` (hex `0x{struct.unpack('>I', b[:4])[0]:08X}`)")
    return lines

def main():
    if len(sys.argv) < 3:
        print("Usage: python3 tools/diff/dump_stub_bundle.py <output.md> <unit1> [unit2 ...]")
        sys.exit(1)

    out_path = sys.argv[1]
    units = sys.argv[2:]

    # Header info
    with open("configure.py") as f:
        cfg = f.read()
    matching_count = len(re.findall(r"Object\(Matching,", cfg))
    nonmatching_count = len(re.findall(r"Object\(NonMatching,", cfg))
    head_hash = run_cmd(["git", "rev-parse", "--short", "HEAD"]).strip()
    sha_check = run_cmd(["sha1sum", "-c", "config/GJXP51/build.sha1"]).strip()

    dol_path = "orig/GJXP51/sys/main.dol"
    dol_sections = get_dol_header(dol_path) if os.path.exists(dol_path) else []

    lines = []
    lines.append(f"# Stub Bundle ({len(units)} units)\n")
    lines.append(f"> **Repository State:** `{head_hash}` | **Matching:** `{matching_count}` | **NonMatching:** `{nonmatching_count}`")
    lines.append(f"> **DOL Verification:** `{sha_check}`\n")
    lines.append("---\n")

    for u in units:
        lines.append(f"## Unit: `{u}`\n")

        retail_obj = f"build/GJXP51/obj/game/{u}.o"
        src_file = f"src/game/{u}.cpp"
        cand_obj = f"build/GJXP51/src/game/{u}.o"

        # 1. Symbol list from readelf
        syms_text = ""
        symbols_found = set()
        if os.path.exists(retail_obj):
            syms_out = run_cmd(["build/binutils/powerpc-eabi-readelf", "-s", "-W", retail_obj])
            lines.append("### Symbol Table (`readelf -s -W`)\n```text")
            for l in syms_out.splitlines():
                if "UND" in l or "FUNC" in l or "OBJECT" in l:
                    lines.append(l)
                    parts = l.split()
                    if len(parts) >= 8:
                        symbols_found.add(parts[7])
            lines.append("```\n")

        # 2. Rodata Table
        if dol_sections and symbols_found:
            rodata_lines = resolve_rodata_floats(dol_path, dol_sections, symbols_found)
            if rodata_lines:
                lines.append("### Rodata Values Table\n" + "\n".join(rodata_lines) + "\n")

        # 3. Current source
        if os.path.exists(src_file):
            with open(src_file, "r") as f:
                src_code = f.read()
            lines.append(f"### Current Source (`{src_file}`)\n```cpp\n{src_code.strip()}\n```\n")
        else:
            lines.append(f"### Current Source\n*(File `{src_file}` does not exist)*\n")

        # 4. Retail disassembly
        cand_insns = 0
        if os.path.exists(retail_obj):
            dump = run_cmd(["build/binutils/powerpc-eabi-objdump", "-dr", "-M", "broadway", retail_obj])
            lines.append(f"### Retail Disassembly (`{retail_obj}`)\n```text\n{dump.strip()}\n```\n")

        # 5. Residual Diff (only if candidate exists and has > 1 insn)
        if os.path.exists(cand_obj):
            cand_dump = run_cmd(["build/binutils/powerpc-eabi-objdump", "-d", cand_obj])
            cand_insns = len([l for l in cand_dump.splitlines() if re.match(r"^\s*[0-9a-f]+:", l)])

        if os.path.exists(retail_obj) and os.path.exists(cand_obj) and cand_insns > 1:
            diff = run_cmd(["python3", "tools/diff/objdiff_side.py", retail_obj, cand_obj])
            lines.append(f"### Residual Diff (Side-by-Side)\n```text\n{diff.strip()}\n```\n")

        lines.append("\n---\n")

    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    with open(out_path, "w") as f:
        f.write("\n".join(lines))

    print(f"Bundle successfully generated at {out_path} ({os.path.getsize(out_path)} bytes)")

if __name__ == "__main__":
    main()
