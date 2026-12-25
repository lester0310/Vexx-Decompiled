"""tools/names/pair_methods.py: C++ names of shared classes and their retail symbols; and the wrapper's check for a missing object."""
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools/names"))
import pair_methods  # noqa: E402

RETAIL = {name: name for name in (
    "SetPosition__6CActorFRC7vector3", "Refresh__6CActorCFv", "__dt__6CActorFv", "m_ZeroVector__6CActor", "fn_800D2B60",
    "CActor::SetRotation", "AddAssociatesIntermediate", "__nw__FUi")}
RETAIL["__ct__6CActorFPCcPCcPCc"] = "__ct__6CActorFPCcPCcPCc_800BA2D4"


class RetailName(unittest.TestCase):
    def test_methods_and_special_names(self):
        for name, wanted in (
                ("SetPosition__6CActorRC7vector3", "SetPosition__6CActorFRC7vector3"),
                ("Refresh__C6CActor", "Refresh__6CActorCFv"),
                ("_._6CActor", "__dt__6CActorFv"),
                ("__6CActorPCcN21", "__ct__6CActorFPCcPCcPCc_800BA2D4"),  # a local symbol has its address in the objects
                ("_6CActor.m_ZeroVector", "m_ZeroVector__6CActor"),
                ("fn_800D2B60__6CActorfff", "fn_800D2B60"),
                ("SetRotation__6CActorRC10quaternion", "CActor::SetRotation"),
                ("AddAssociatesIntermediate__6CActor", "AddAssociatesIntermediate"),
                ("__builtin_new", "__nw__FUi"),
                ("SetPosition__6CActorf", None)):
            self.assertEqual(pair_methods.retail_name(name, RETAIL), wanted, name)

    def test_pairs_are_added_kept_and_removed(self):
        names = {"Refresh__C6CActor": "U", "_vt.11CWaterActor": "U", "x_sqrt__Ff": "U", "Lost__6CActor": "U"}
        old = [["_vt.11CWaterActor", "lbl_802AECD0"], ["Gone__6CActor", "Gone__6CActorFv"]]
        pairs, missing = pair_methods.pairs_for(names, old, dict(RETAIL, x_sqrt__Ff="x_sqrt__Ff"))
        self.assertEqual(pairs, [["_vt.11CWaterActor", "lbl_802AECD0"], ["Refresh__C6CActor", "Refresh__6CActorCFv"]])
        self.assertEqual(missing, ["Lost__6CActor"])


class Wrapper(unittest.TestCase):
    def test_success_without_an_object_is_an_error(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            (root / "tools").mkdir()
            (root / "build/tools").mkdir(parents=True)
            wrapper = root / "tools/wibo"
            wrapper.write_text((ROOT / "tools/wibo").read_text())
            fake = root / "build/tools/wibo"
            fake.write_text("#!/bin/sh\nexit 0\n")
            for path in (wrapper, fake):
                os.chmod(path, 0o755)
            old = root / "old.o"
            old.write_text("old")
            done = subprocess.run([str(wrapper), "build/x/ngccc.exe", "-c", "-o", str(old), "a.cpp"], capture_output=True, text=True)
            self.assertNotEqual(done.returncode, 0)
            self.assertFalse(old.exists())


if __name__ == "__main__":
    unittest.main()
