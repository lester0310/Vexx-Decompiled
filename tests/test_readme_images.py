"""Pictures of README.md: valid SVG without scripts, with the figures of the naming phase."""
import os
import sys
import tempfile
import unittest
from pathlib import Path
from xml.etree import ElementTree

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from readme_images import write_images  # noqa: E402

NAMING = {"total": 200, "named": 50, "counts": {"before": 30, "ps2": 20, "inferred": 0, "other": 0},
          "areas": [{"number": 1, "title": "Actors & paths", "named": 50, "total": 150}, {"number": 0, "title": "Rest", "named": 0, "total": 50}]}
DATA = {"kinds": [{"key": "constants", "title": "Fixed values", "done": 3000, "total": 12000}], "done": 3000, "total": 12000}
SECTIONS = [{"key": "span01", "number": 1, "title": "Actors & paths", "matched": 9, "reported": 10, "color": "#111111"},
            {"key": "other", "number": 0, "title": "Rest", "matched": 5, "reported": 5, "color": "#222222"}]


class ReadmeImagesTests(unittest.TestCase):
    def test_files(self):
        with tempfile.TemporaryDirectory() as folder:
            write_images((190, 200), NAMING, DATA, {"whole": 3, "total": 4}, [("1–2", "Tool", "done"), ("3", "Names", "current")],
                         [("before", "Known", "#333333"), ("ps2", "PS2", "#444444"), ("inferred", "Ours", "#555555")],
                         ["#222222", "#111111"], SECTIONS, {"span01": (0, 0, 700, 1000), "other": (700, 0, 300, 1000)},
                         "2026-12-25", Path(folder))
            texts = {p.name: p.read_text(encoding="utf-8") for p in Path(folder).iterdir()}
        self.assertEqual(sorted(texts), ["map-dark.svg", "map-light.svg", "phase-dark.svg", "phase-light.svg"])
        for value in texts.values():
            ElementTree.fromstring(value)
            self.assertNotIn("<script", value)
        self.assertIn("25.0%", texts["phase-light.svg"])
        self.assertIn("190 of 200 functions", texts["phase-light.svg"])
        self.assertIn("50 of 200 functions have a name.", texts["phase-dark.svg"])
        self.assertIn("3 of 12 KB are defined", texts["phase-light.svg"])
        self.assertIn("90.0%", texts["map-light.svg"])


if __name__ == "__main__":
    unittest.main()
