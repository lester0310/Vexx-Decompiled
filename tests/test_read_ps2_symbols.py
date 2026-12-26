"""The table of PS2 functions is read from the symbol table, also for bindings that readelf shows with a space."""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools/names"))
import read_ps2_symbols  # noqa: E402


def elf(symbols):
    """A little-endian ELF with one symbol table: (name, address, size, binding, type)."""
    strings, table = b"\0", b""
    for name, address, size, binding, kind in symbols:
        table += struct.pack("<IIIBBH", len(strings), address, size, binding << 4 | kind, 0, 1)
        strings += name.encode() + b"\0"
    header = 0x34
    at_table, at_strings = header, header + len(table)
    at_sections = at_strings + len(strings)
    sections = struct.pack("<10I", *[0] * 10)
    sections += struct.pack("<10I", 0, 2, 0, 0, at_table, len(table), 2, 0, 4, 16)
    sections += struct.pack("<10I", 0, 3, 0, 0, at_strings, len(strings), 0, 0, 1, 0)
    head = bytearray(header)
    struct.pack_into("<I", head, 0x20, at_sections)
    struct.pack_into("<HHH", head, 0x2E, 40, 3, 0)
    return bytes(head) + table + strings + sections


class Functions(unittest.TestCase):
    def test_every_binding_keeps_its_name(self):
        data = elf([("shared<i>__Fv", 0x200, 8, 13, 2), ("own__Fv", 0x100, 4, 0, 2), ("all__Fv", 0x300, 12, 1, 2)])
        self.assertEqual(read_ps2_symbols.functions(data),
                         [(0x100, 4, "LOCAL", "own__Fv"), (0x200, 8, "WEAK", "shared<i>__Fv"), (0x300, 12, "GLOBAL", "all__Fv")])

    def test_only_functions_with_an_address(self):
        self.assertEqual(read_ps2_symbols.functions(elf([("data", 0x100, 4, 1, 1), ("missing__Fv", 0, 0, 1, 2)])), [])


if __name__ == "__main__":
    unittest.main()
