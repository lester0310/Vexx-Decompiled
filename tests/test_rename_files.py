"""Tests of tools/names/rename_files.py."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools/names"))
import rename_files as rf  # noqa: E402


def row(file, unit, evidence="class", action="rename"):
    return {"file": file, "our_units": unit, "evidence": evidence, "action": action}


class RenameFiles(unittest.TestCase):
    def test_plan_leaves_out_platform_files_and_unknown_names(self):
        rows = [row("Camera.cpp", "camera.cpp"), row("PS2Fog.cpp", "fog.cpp", "platform"), row("glue (name not known)", "glue.cpp", "none"),
                row("Level.cpp", "a.cpp b.cpp", action="join")]
        self.assertEqual([(o, n) for _, o, n in rf.plan(rows, {"camera.cpp", "fog.cpp", "glue.cpp"})], [("camera", "Camera")])

    def test_plan_stops_when_the_name_is_taken(self):
        with self.assertRaises(SystemExit):
            rf.plan([row("Fonts.cpp", "text_fonts.cpp")], {"text_fonts.cpp", "fonts.cpp"})

    def test_names_are_replaced_whole_and_once(self):
        text, count = rf.replace_all('"game/iff.cpp" "game/iff_a.cpp" "game/font.cpp"', {"iff": "Iff", "font": "iff"}, '"game/{}.cpp"')
        self.assertEqual((text, count), ('"game/Iff.cpp" "game/iff_a.cpp" "game/iff.cpp"', 2))

    def test_mark_is_added_once(self):
        once = rf.mark("// Vexx\nint a;\n")
        self.assertEqual(once, "// Vexx\n" + rf.MARK + "int a;\n")
        self.assertEqual(rf.mark(once), once)


if __name__ == "__main__":
    unittest.main()
