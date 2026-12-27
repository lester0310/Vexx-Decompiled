"""README progress badges and table follow the dashboard figures."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from readme_progress import README, update_readme  # noqa: E402

STATS = {
    "units_matched": 1870, "units_total": 1957,
    "fn_matched": 3700, "fn_total": 10260,
    "code_matched": 600000, "code_total": 2366308,
    "fn_named": 2608, "fn_nameable": 10715,
    "data_done": 700, "data_total": 1000, "data_kept_out": 88,
    "dol_ok": True, "report_date": "2026-12-22",
    "dol_units": 2115, "dol_functions": 10715, "dol_code": 2440192,
}

SAMPLE = """intro
![Status](https://img.shields.io/badge/Status-WIP-orange?style=flat-square)
![Names](https://img.shields.io/badge/old-0-d29922?style=flat-square)
![DOL](https://img.shields.io/badge/old-4-2ea44f?style=flat-square)

## Progress

<!-- progress:start (anything) -->
stale table
<!-- progress:end -->

Hand-written text after the block.
"""


class ReadmeProgressTests(unittest.TestCase):
    def test_finished_figures_name_the_whole_program(self):
        out = update_readme(SAMPLE, dict(STATS, fn_matched=10715, fn_total=10715, dol_functions=10715))
        self.assertIn("| Functions | 10,715 | 10,715 | 100.0% |", out)
        self.assertIn("are those of the whole `main.dol`", out)

    def test_unfinished_is_never_100_percent(self):
        out = update_readme(SAMPLE, dict(STATS, fn_matched=9999, fn_total=10000))
        self.assertIn("| Functions | 9,999 | 10,000 | 99.9% |", out)

    def test_rewrites_badges_and_block_only(self):
        out = update_readme(SAMPLE, STATS)
        self.assertIn("badge/main.dol-SHA--1%20OK-2ea44f", out)
        self.assertIn("| Units configured `Matching` | 1,870 | 1,957 | 95.6% |", out)
        self.assertIn("| Data bytes in the source (whole DOL) | 700 | 1,000 | 70.0% |", out)
        self.assertIn("leaves out 88 bytes", out)
        self.assertIn("`build/GJXP51/report.json` (2026-12-22):", out)
        self.assertIn("badge/Functions%20with%20a%20name-2608%20%2F%2010715%20(24.3%25)-d29922", out)
        self.assertIn("2,608 of 10,715 functions have a name", out)
        self.assertNotIn("stale table", out)
        self.assertIn("![Status](https://img.shields.io/badge/Status-WIP-orange?style=flat-square)", out)
        self.assertTrue(out.endswith("Hand-written text after the block.\n"))

    def test_idempotent(self):
        once = update_readme(SAMPLE, STATS)
        self.assertEqual(update_readme(once, STATS), once)

    def test_dol_failure_is_shown(self):
        out = update_readme(SAMPLE, dict(STATS, dol_ok=False))
        self.assertIn("badge/main.dol-SHA--1%20FAIL-cf222e", out)
        self.assertIn("| `main.dol` SHA-1 | — | — | **FAIL** |", out)

    def test_missing_markers_raise(self):
        with self.assertRaises(ValueError):
            update_readme(SAMPLE.replace("<!-- progress:end -->", ""), STATS)

    def test_missing_badge_raises(self):
        with self.assertRaises(ValueError):
            update_readme(SAMPLE.replace("![DOL]", "![Bytes]"), STATS)

    def test_repo_readme_has_all_anchors(self):
        update_readme(README.read_text(encoding="utf-8"), STATS)


if __name__ == "__main__":
    unittest.main()
