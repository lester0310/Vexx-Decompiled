#!/usr/bin/env python3
"""Write the functions of the PS2 build as a table: address, size, binding, name.

The other tools here read analysis-notes/runs/root-data/vexx_ps2_funcs.tsv. An earlier version of that table came from the
text of `readelf`, which shows binding 13 of this compiler (functions that many files share, such as `find<...>`) as
`<processor specific>`. The space moved the columns, and 881 functions lost their names. This reads the symbol table itself.

    python3 tools/names/read_ps2_symbols.py                # compare with the table that is there
    python3 tools/names/read_ps2_symbols.py --write
"""
import argparse
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
ELF = ROOT / "tools/ref/vexx_ps2/XXXX_123.45_PS2"
TABLE = ROOT / "analysis-notes/runs/root-data/vexx_ps2_funcs.tsv"
BINDING = {0: "LOCAL", 1: "GLOBAL", 2: "WEAK", 13: "WEAK"}  # 13: one copy for all files that have the function
SYMTAB, FUNCTION = 2, 2


def functions(data):
    """Return the sorted (address, size, binding, name) of all functions in the symbol table of a 32-bit little-endian ELF."""
    offset, = struct.unpack_from("<I", data, 0x20)
    size, count, _ = struct.unpack_from("<HHH", data, 0x2E)
    sections = [struct.unpack_from("<10I", data, offset + i * size) for i in range(count)]
    found = set()
    for section in sections:
        if section[1] != SYMTAB:
            continue
        strings = sections[section[6]][4]
        for at in range(section[4], section[4] + section[5], 16):
            name, address, length, info, _, _ = struct.unpack_from("<IIIBBH", data, at)
            if info & 15 == FUNCTION and address:
                start = strings + name
                found.add((address, length, BINDING.get(info >> 4, "GLOBAL"), data[start:data.index(b"\0", start)].decode("latin-1")))
    return sorted(found)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--write", action="store_true")
    args = parser.parse_args()
    rows = functions(ELF.read_bytes())
    text = "ps2_addr\tsize\tbind\tname\n" + "".join("0x%08x\t%d\t%s\t%s\n" % row for row in rows)
    if TABLE.exists():
        old = {tuple(line.split("\t")[i] for i in (0, 1, 3)) for line in TABLE.read_text().splitlines()[1:]}
        new = {tuple(line.split("\t")[i] for i in (0, 1, 3)) for line in text.splitlines()[1:]}
        print("%d functions; %d are new or changed, %d of the table are gone" % (len(rows), len(new - old), len(old - new)))
        for row in sorted(old - new)[:5]:
            if row[2] != "DEFAULT":
                print("gone:", *row)
    if args.write:
        TABLE.parent.mkdir(parents=True, exist_ok=True)
        TABLE.write_text(text)


if __name__ == "__main__":
    main()
