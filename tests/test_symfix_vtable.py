"""The method tables that symfix.py compares with the retail ones."""
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import symfix  # noqa: E402

ADDRESSES = {"__dt__1AFv": 0x80001000, "Run__1AFv": 0x80001040}


class TableWords(unittest.TestCase):
    def test_functions_get_their_retail_address(self):
        words = symfix.table_words(struct.pack(">6I", 0, 0, 0, 0, 0, 0), [(12, "__dt__1AFv", 0), (20, "Run__1AFv", 4)], ADDRESSES)
        self.assertEqual(words, [0, 0, 0, 0x80001000, 0, 0x80001044])

    def test_other_words_stay(self):
        self.assertEqual(symfix.table_words(struct.pack(">2I", 7, 8), [], ADDRESSES), [7, 8])

    def test_an_unknown_function_is_refused(self):
        with self.assertRaisesRegex(ValueError, "no retail symbol"):
            symfix.table_words(bytes(8), [(4, "Other__1AFv", 0)], ADDRESSES)


AS = symfix.OBJCOPY.with_name("powerpc-eabi-as")
SECTION = ".gnu.linkonce.d._vt.1A"
SOURCE = """
    .text
    .globl Run__1AFv
Run__1AFv: blr
%s
    .section .rodata
    .long 5
    .section "%s","aw",@progbits
    .globl _vt.1A
_vt.1A: .long 0, Run__1AFv, Other__1AFv, %s
"""


@unittest.skipUnless(AS.exists(), "the binutils are not downloaded")
class TableUnit(unittest.TestCase):
    def write(self, local, entry):
        with tempfile.TemporaryDirectory() as folder:
            obj, unit = Path(folder) / "A.o", Path(folder) / "A_table.o"
            subprocess.run([str(AS), "-o", str(obj)], input=SOURCE % (local, SECTION, entry), text=True, check=True)
            symfix.write_table_unit(obj, unit, SECTION, "_vt.1A", "__vt__1A")
            show = lambda *flags: subprocess.run([str(symfix.OBJDUMP), *flags, str(unit)], capture_output=True, text=True, check=True).stdout
            return show("-h"), show("-t"), show("-r")

    def test_the_unit_holds_only_the_table(self):
        sections, symbols, relocations = self.write("", "Run__1AFv + 4")
        self.assertIn(".data         00000010", sections)
        self.assertNotIn(".rodata", sections)
        self.assertRegex(symbols, r"\.data\s+\w+ __vt__1A")
        self.assertRegex(symbols, r"\*UND\*\s+\w+ Run__1AFv")
        self.assertEqual(relocations.count("R_PPC_ADDR32"), 3)
        self.assertIn("Run__1AFv+0x00000004", relocations)

    def test_a_function_of_the_file_only_is_refused(self):
        with self.assertRaisesRegex(ValueError, "this file only"):
            self.write("Hidden: blr", "Hidden")


if __name__ == "__main__":
    unittest.main()
