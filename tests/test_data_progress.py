"""Data figures of the dashboard come from the sections of report.json."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from data_progress import KEPT_OUT, measure  # noqa: E402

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
        self.assertEqual((r["done"], r["total"], r["kept_out"]), (15, 65, 0))

    def test_content_that_stays_out_is_not_in_the_total(self):
        address, size, _ = KEPT_OUT[0]
        unit = {"name": "main/auto_04_%08X_data" % (address - 8), "sections": [{"name": ".data", "size": str(size + 8)}]}
        r = measure({"units": REPORT["units"] + [unit]})
        self.assertEqual((r["done"], r["total"], r["kept_out"]), (15, 65 + 8, size))

    def test_linked_content_counts_as_usual(self):
        address, size, _ = KEPT_OUT[0]
        unit = {"name": "main/auto_04_%08X_data" % address, "metadata": {"complete": True}, "sections": [{"name": ".data", "size": str(size)}]}
        r = measure({"units": [unit]})
        self.assertEqual((r["done"], r["total"], r["kept_out"]), (size, size, 0))


if __name__ == "__main__":
    unittest.main()
