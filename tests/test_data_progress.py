"""Data figures of the dashboard come from the sections of report.json."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from data_progress import measure  # noqa: E402

REPORT = {"units": [
    {"name": "main/game/a", "metadata": {"complete": True},
     "sections": [{"name": ".text", "size": "400"}, {"name": ".rodata", "size": "10"}, {"name": ".bss", "size": "5"}]},
    {"name": "main/game/b", "metadata": {"complete": False}, "sections": [{"name": ".rodata", "size": "20"}]},
    {"name": "main/auto_04_80000000_data", "sections": [{"name": ".data", "size": "30"}, {"name": ".sbss"}]},
]}


class DataProgressTests(unittest.TestCase):
    def test_only_data_of_linked_units_counts(self):
        r = measure(REPORT)
        self.assertEqual([(k["key"], k["done"], k["total"]) for k in r["kinds"]],
                         [("constants", 10, 30), ("tables", 0, 30), ("memory", 5, 5)])
        self.assertEqual((r["done"], r["total"]), (15, 65))


if __name__ == "__main__":
    unittest.main()
