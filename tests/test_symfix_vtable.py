"""The method tables that symfix.py compares with the retail ones."""
import struct
import sys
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


if __name__ == "__main__":
    unittest.main()
