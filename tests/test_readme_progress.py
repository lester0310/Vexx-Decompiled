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
    "dol_ok": True, "report_date": "2026-12-22",
    "dol_units": 2115, "dol_functions": 10715, "dol_code": 2440192,
}

SAMPLE = """intro
![Status](https://img.shields.io/badge/Status-WIP-orange?style=flat-square)
![Names](https://img.shields.io/badge/old-0-d29922?style=flat-square)
![Units](https://img.shields.io/badge/old-1-2ea44f?style=flat-square)
![Functions](https://img.shields.io/badge/old-2-3fb950?style=flat-square)
![Code](https://img.shields.io/badge/old-3-d29922?style=flat-square)
![DOL](https://img.shields.io/badge/old-4-2ea44f?style=flat-square)

## Progress

<!-- progress:start (anything) -->
stale table
<!-- progress:end -->

Hand-written text after the block.
"""


class ReadmeProgressTests(unittest.TestCase):
    def test_rewrites_badges_and_block_only(self):
        out = update_readme(SAMPLE, STATS)
        self.assertIn("badge/Game%20units-1870%20%2F%201957%20(95.6%25)-2ea44f", out)
        self.assertIn("badge/Game%20functions-3700%20%2F%2010260%20(36.1%25)-3fb950", out)
        self.assertIn("badge/Game%20code-25.4%25-3fb950", out)
        self.assertIn("badge/main.dol-SHA--1%20OK-2ea44f", out)
        self.assertIn("| Units configured `Matching` | 1,870 | 1,957 | 95.6% |", out)
        self.assertIn("`build/GJXP51/report.json` (2026-12-22):", out)
        self.assertIn("badge/Functions%20with%20a%20name-2608%20%2F%2010715%20(24.3%25)-d29922", out)
        self.assertIn("2,608 of 10,715 functions of the whole DOL have a name", out)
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
            update_readme(SAMPLE.replace("![Code]", "![Bytes]"), STATS)

    def test_repo_readme_has_all_anchors(self):
        update_readme(README.read_text(encoding="utf-8"), STATS)


if __name__ == "__main__":
    unittest.main()
