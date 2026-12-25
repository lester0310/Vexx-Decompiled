"""Two spellings of one function in an object get their retail name in separate objcopy calls."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
import symfix  # noqa: E402


class Rounds(unittest.TestCase):
    def test_a_target_occurs_once_in_a_round(self):
        a, b, c = ["a", "x"], ["b", "x"], ["c", "y", "ctor"]
        self.assertEqual(symfix.rounds([a, b, c]), [[a, c], [b]])
        self.assertEqual(symfix.rounds([a, c]), [[a, c]])
        self.assertEqual(symfix.rounds([]), [])


if __name__ == "__main__":
    unittest.main()
