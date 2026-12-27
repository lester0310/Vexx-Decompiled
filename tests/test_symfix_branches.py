"""The real distance in conditional branches that carry a prediction hint."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
import symfix  # noqa: E402


class HintedBranchTests(unittest.TestCase):
    def test_backward_loop_gets_its_distance(self):
        # SkinOneBone, 0x12CC -> 0x129C: retail has 42 20 ff d0
        self.assertEqual(symfix.hinted_distance(0x4220129C, 0x12CC, 0x129C), 0x4220FFD0)

    def test_forward_branch(self):
        self.assertEqual(symfix.hinted_distance(0x42200000, 0x100, 0x120), 0x42200020)

    def test_other_instructions_stay(self):
        for word in (0x4082FFAC, 0x42000010, 0x48001340, 0x42200012):  # no hint, no hint, b, absolute
            self.assertIsNone(symfix.hinted_distance(word, 0x100, 0x120))

    def test_out_of_reach_stops(self):
        with self.assertRaises(ValueError):
            symfix.hinted_distance(0x42200000, 0, 0x8000)


if __name__ == "__main__":
    unittest.main()
