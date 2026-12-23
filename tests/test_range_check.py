"""range_check.py must accept a constant only when its value is the retail value."""
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "diff"))
import range_check

RETAIL = b"\x3f\x80\x00\x00not found: %s\0"
LFS, LFD, ADDI = 48 << 26, 50 << 26, 14 << 26


def retail(address, size):
    if address + size > len(RETAIL):
        raise ValueError("outside")
    return RETAIL[address:address + size]


class SameConstant(unittest.TestCase):
    def test_equal_float(self):
        self.assertTrue(range_check.same_constant(LFS, b"\0\0\0\0\x3f\x80\x00\x00", 4, retail, 0))

    def test_other_float(self):
        self.assertFalse(range_check.same_constant(LFS, b"\x3f\x80\x00\x01", 0, retail, 0))

    def test_double_compares_eight_bytes(self):
        self.assertFalse(range_check.same_constant(LFD, b"\x3f\x80\x00\x00\0\0\0\0", 0, retail, 0))

    def test_string(self):
        self.assertTrue(range_check.same_constant(ADDI, b"not found: %s\0", 0, retail, 4))

    def test_string_with_a_missing_space(self):
        self.assertFalse(range_check.same_constant(ADDI, b"not found:%s\0", 0, retail, 4))

    def test_no_end_or_outside_the_image(self):
        self.assertFalse(range_check.same_constant(ADDI, b"not found", 0, retail, 4))
        self.assertFalse(range_check.same_constant(LFS, b"\0\0\0\0", 0, retail, 100))


class CompileLine(unittest.TestCase):
    COMMAND = ("env A=b tools/wibo ngccc.exe -O2 -mps-float -MMD -c -o build/GJXP51/src/game/suite.o src/game/suite.cpp"
               " && python3 tools/transform_dep.py x.d x.d")

    def test_source_output_and_flags(self):
        line = range_check.compile_line(self.COMMAND, "suite", "src/game/new.cpp", "out/new.o", ["-mps-float", "-Wall"])
        self.assertEqual(line, "env A=b tools/wibo ngccc.exe -O2 -mps-float -Wall -c -o out/new.o src/game/new.cpp".split())

    def test_unknown_line_stops(self):
        with self.assertRaises(ValueError):
            range_check.compile_line(self.COMMAND, "other", "src/game/new.cpp", "out/new.o", [])


if __name__ == "__main__":
    unittest.main()
