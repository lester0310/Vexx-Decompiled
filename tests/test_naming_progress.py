"""Naming figures on the dashboard come from symbols.txt and names.tsv."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
from naming_progress import measure_files, measure, parse_names, parse_symbols, readable  # noqa: E402

SYMBOLS = """main = .text:0x80003000; // type:function size:0x10 scope:global
SetHideTime__6CActorFf = .text:0x80003010; // type:function size:0x10 scope:global
Helper = .text:0x80003020; // type:function size:0x10
fn_80004000 = .text:0x80004000; // type:function size:0x10
fn_0x80004010 = .text:0x80004010; // type:function size:0x10
lbl_80005000 = .data:0x80005000; // type:object size:0x4
_g_Game = .bss:0x80005004; // type:object size:0x4
"""
NAMES = ("address\tname\tevidence\tconfidence\tdate\tnote\n"
         "0x80003010\tSetHideTime__6CActorFf\tPS2\thigh\t2026-12-25\tsame code\n"
         "0x80003020\tHelper\tINFERRED\tmedium\t2026-12-25\tours\n"
         "0x80004000\tNotApplied\tPS2\tlow\t2026-12-25\tnot in symbols.txt yet\n")


class NamingProgressTests(unittest.TestCase):
    def setUp(self):
        self.result = measure(parse_symbols(SYMBOLS), parse_names(NAMES),
                              [(1, 0x80003000, 0x80003100, "First")], ["fn_80004000", "actor"])

    def test_counts(self):
        r = self.result
        self.assertEqual((r["named"], r["total"]), (3, 5))
        self.assertEqual(r["counts"], {"before": 1, "ps2": 1, "inferred": 1, "other": 0})
        self.assertEqual((r["objects_named"], r["objects_total"]), (1, 2))
        self.assertEqual((r["files_named"], r["files_total"]), (1, 2))

    def test_a_listed_name_counts_only_when_it_is_applied(self):
        self.assertNotIn("0x80004000", [row["address"] for row in self.result["rows"]])

    def test_areas_add_up(self):
        areas = self.result["areas"]
        self.assertEqual([(a["number"], a["named"], a["total"]) for a in areas], [(1, 3, 3), (0, 0, 2)])

    def test_readable(self):
        self.assertEqual(readable("SetHideTime__6CActorFf"), "CActor::SetHideTime")
        self.assertEqual(readable("__ct__6CActorFv"), "CActor::CActor")
        self.assertEqual(readable("x_strlen__FPCc"), "x_strlen__FPCc")

    def test_original_files(self):
        text = "file\taction\nA.cpp\tdone\nB.cpp\trename\nC.cpp\tjoin\nD.cpp\tsplit first\n"
        self.assertEqual(measure_files(text), {"total": 4, "whole": 2, "joined": 1, "rename": 1, "join": 1, "split": 1, "border": 0})


if __name__ == "__main__":
    unittest.main()
