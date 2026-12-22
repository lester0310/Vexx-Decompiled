"""Removing the stand-ins for functions that the original linker stripped."""
import os
import sys
import unittest
from pathlib import Path

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
import symfix  # noqa: E402

SYMBOLS = """
00000000 l    d  .stripped\t00000000 .stripped
00000000 g     F .stripped\t00000014 stand_in
00000000 g     F .text\t00000010 real_function
"""
RELOCS = """
RELOCATION RECORDS FOR [%s]:
OFFSET   TYPE              VALUE
00000002 R_PPC_ADDR16_HA   %s
"""


class StrippedSectionTests(unittest.TestCase):
    def test_only_the_stand_ins_are_listed(self):
        self.assertEqual(symfix.section_symbols(SYMBOLS, ".stripped"), ["stand_in"])

    def test_own_relocations_are_not_outside_uses(self):
        self.assertEqual(symfix.outside_uses(RELOCS % (".stripped", ".rodata+0x8"), ".stripped", ["stand_in"]), [])
        self.assertEqual(symfix.outside_uses(RELOCS % (".stripped", "stand_in"), ".stripped", ["stand_in"]), [])

    def test_a_use_from_real_code_is_found(self):
        for value in ("stand_in", "stand_in+0x4", ".stripped", ".stripped+0x00000008"):
            self.assertEqual(len(symfix.outside_uses(RELOCS % (".text", value), ".stripped", ["stand_in"])), 1)

    def test_no_other_section_can_be_stripped(self):
        with self.assertRaises(ValueError):
            symfix.strip_section(Path("unused.o"), ".text")


if __name__ == "__main__":
    unittest.main()
