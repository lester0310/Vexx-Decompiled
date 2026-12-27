"""Snapshots of dashboard-history.jsonl as the History tab shows them."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from dashboard_history import KEPT_OUT_BYTES, compact  # noqa: E402

OLD = {"time": "2026-12-19 06:46 UTC", "matching_units": 1, "total_units": 4, "matched_bytes": 30, "total_bytes": 100,
       "functions_matched": 3, "functions_total": 9, "spans": {"1": [10, 40], "2": [5, 20]}}
NEW = dict(OLD, time="2026-12-25 17:02 UTC", functions_named=5, functions_nameable=12, data=[7, 20], data_kept_out=3)


class DashboardHistoryTests(unittest.TestCase):
    def test_sorted_with_iso_times(self):
        self.assertEqual([r["t"] for r in compact([NEW, OLD])], ["2026-12-19T06:46Z", "2026-12-25T17:02Z"])

    def test_code_outside_the_areas_is_the_rest(self):
        self.assertEqual(compact([OLD])[0]["s"][0], [15, 40])

    def test_old_snapshots_have_no_names(self):
        self.assertIsNone(compact([OLD])[0]["n"])
        self.assertEqual(compact([NEW])[0]["n"], [5, 12])
        self.assertIsNone(compact([OLD])[0]["d"])
        self.assertEqual(compact([NEW])[0]["d"], [7, 20])

    def test_old_data_totals_lose_the_content_that_stays_out(self):
        self.assertEqual(compact([dict(OLD, data=[7, KEPT_OUT_BYTES + 20])])[0]["d"], [7, 20])

    def test_original_files(self):
        self.assertIsNone(compact([OLD])[0]["o"])
        self.assertEqual(compact([dict(OLD, time="2026-12-26 02:06 UTC")])[0]["o"], [165, 257])
        self.assertEqual(compact([dict(NEW, files=[8, 9])])[0]["o"], [8, 9])

    def test_incomplete_lines_are_skipped(self):
        self.assertEqual(compact([{"time": "2026-12-19 06:46 UTC"}]), [])


if __name__ == "__main__":
    unittest.main()
