"""Recorded asm exceptions must not let any other asm through."""
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import asmcheck

UNIT = "src/game/x_math.cpp"


def hits(function, n):
    return [(1, "ps_mul 0,2,2", function)] * n


class AsmExceptions(unittest.TestCase):
    def test_exact_count_is_allowed(self):
        self.assertEqual(asmcheck.split_exceptions(UNIT, hits("x_sqrt__Ff", 11)), ([], 11))

    def test_other_count_fails(self):
        left, ok = asmcheck.split_exceptions(UNIT, hits("x_sqrt__Ff", 12))
        self.assertEqual((len(left), ok), (12, 0))

    def test_other_function_or_unit_fails(self):
        self.assertEqual(len(asmcheck.split_exceptions(UNIT, hits("x_sin__Ff", 1))[0]), 1)
        self.assertEqual(len(asmcheck.split_exceptions("src/game/fog.cpp", hits("x_sqrt__Ff", 11))[0]), 11)

    def test_every_exception_is_documented(self):
        doc = (ROOT / "docs" / "asm-exceptions.md").read_text()
        for unit, functions in asmcheck.ASM_EXCEPTIONS.items():
            for name in functions:
                self.assertIn(name, doc)


if __name__ == "__main__":
    unittest.main()
