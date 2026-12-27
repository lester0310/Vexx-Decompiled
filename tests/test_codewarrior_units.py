"""CodeWarrior (Dolphin SDK) support in the asm gates and the unit verifier."""
import sys
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))

import asmcheck
import lint_fakes
import verify_unit


class CodeWarriorAsmGates(unittest.TestCase):
    def test_asmcheck_counts_asm_functions_and_blocks(self):
        src = "asm void f() {\n nofralloc\n blr\n}\nvoid g() {\n asm { sync }\n}\n"
        self.assertEqual(asmcheck.count_cw_asm(src), [(3, "blr", "f"), (6, "sync", "g")])

    def test_asmcheck_names_the_function_of_each_instruction(self):
        src = ("asm int f(int a);\nasm int f(int a) {\n nofralloc\nat: addi r3, r3, 1; nop\n entry end\n b at\n}\n"
               "void g(int a) {\n if (a) {\n  asm {\n   isync\n  }\n }\n}\n"
               'void h() { asm("nop"); }\n')
        self.assertEqual(asmcheck.count_cw_asm(src), [
            (4, "addi r3, r3, 1", "f"), (4, "nop", "f"), (6, "b at", "f"), (11, "isync", "g"), (15, "asm", None)])

    def test_asm_without_a_recorded_function_is_never_allowed(self):
        unit = "src/game/sdk_db.cpp"
        hits = asmcheck.count_cw_asm("asm void other() {\n nofralloc\n mfmsr r3\n blr\n}\n")
        self.assertEqual(len(asmcheck.split_exceptions(unit, hits)[0]), 2)
        self.assertEqual(len(asmcheck.split_exceptions(unit, [(1, "asm", None)])[0]), 1)

    def test_asmcheck_ignores_comments_and_strings(self):
        src = '// asm here\n/* asm\n asm */\nconst char* s = "asm";\nint asmCount;\n'
        self.assertEqual(asmcheck.count_cw_asm(src), [])

    def test_lint_flags_asm_function_but_not_gcc_alias(self):
        rule = next(r for r in lint_fakes.RULES if r[0] == "cw-asm-function")[2]
        self.assertTrue(rule.search("asm void f() {"))
        self.assertTrue(rule.search("  asm { sync }"))
        self.assertFalse(rule.search('extern int x __asm__("lbl_80000000");'))
        self.assertFalse(rule.search('extern int x asm("lbl_80000000");'))

    def test_byte_view_through_a_member(self):
        rule = next(r for r in lint_fakes.RULES if r[0] == "char-view")[2]
        for text in ("(char*)self + 8", "(char*)self->m_hands + offset", "(char *)&object.place + 4", "(unsigned char*)a->b.c[2]"):
            self.assertTrue(rule.search(text), text)
        for text in ("(char*)self->m_text;", "(char*)object->name, 4", "(char*)Get(self) + 8"):
            self.assertFalse(rule.search(text), text)

    def test_lint_flags_volatile_locals_but_not_file_scope_variables(self):
        rule = next(r for r in lint_fakes.RULES if r[0] == "volatile-local")[2]
        self.assertTrue(rule.search("void f() {\n    volatile int copy = x;\n}"))
        self.assertFalse(rule.search("volatile unsigned pendingRegisters;\n"))
        self.assertFalse(rule.search("\n\nvolatile unsigned pendingRegisters;\n"))


class CodeWarriorRelocations(unittest.TestCase):
    def test_small_data_offset_is_normalised_and_others_are_kept(self):
        listing = ("000000b2 R_PPC_EMB_SDA21   lbl_a\n"
                   "00000010 R_PPC_EMB_SDA21   lbl_b\n"
                   "00000022 R_PPC_ADDR16_HA   lbl_c\n")
        with mock.patch.object(verify_unit.subprocess, "run",
                               return_value=mock.Mock(stdout=listing)):
            relocs = verify_unit.read_relocs(Path("x.o"))
        self.assertEqual(relocs, {0xB0: ("R_PPC_EMB_SDA21", "lbl_a"),
                                  0x10: ("R_PPC_EMB_SDA21", "lbl_b"),
                                  0x22: ("R_PPC_ADDR16_HA", "lbl_c")})


class CodeWarriorPooledData(unittest.TestCase):
    """References through pooled names compare by position in a matching section."""
    target = verify_unit.parse_data_symbols(
        "00000000 g     O .bss\t00000010 lbl_a\n00000010 g     O .bss\t00000010 lbl_b\n"
        "00000000 g     F .text\t00000010 fn\n")
    compiled = verify_unit.parse_data_symbols(
        "00000000 l       .bss\t00000000 ...bss.0\n00000010 l     O .bss\t00000004 value$12\n"
        "00000000 l     O .data\t00000004 @3\n00000004 l     O .data\t00000004 @3\n")

    def same(self, a, b):
        with mock.patch.object(verify_unit, "GLOBAL_SYMBOLS", {"lbl_x": 0x100, "lbl_y": 0x104}):
            return verify_unit.same_place(a, b, (self.target, self.compiled))

    def test_only_unambiguous_data_symbols_are_kept(self):
        self.assertEqual(self.target, {"lbl_a": (".bss", 0), "lbl_b": (".bss", 16)})
        self.assertNotIn("@3", self.compiled)

    def test_same_offset_matches_and_other_offset_fails(self):
        self.assertTrue(self.same("lbl_a", "...bss.0"))
        self.assertTrue(self.same("lbl_b", "...bss.0+0x00000010"))
        self.assertTrue(self.same("lbl_b", "value$12"))
        self.assertFalse(self.same("lbl_b", "...bss.0"))
        self.assertFalse(self.same("lbl_a", "value$12"))

    def test_external_references_compare_by_address(self):
        self.assertTrue(self.same("lbl_y", "lbl_x+0x00000004"))
        self.assertFalse(self.same("lbl_y", "lbl_x"))
        self.assertFalse(self.same("lbl_y", "unknown"))

    def test_only_alignment_padding_may_be_missing(self):
        self.assertEqual(verify_unit.padded_data(8, b"ab" + bytes(6), 2, b"ab"), b"ab" + bytes(6))
        self.assertIsNone(verify_unit.padded_data(8, b"abc" + bytes(5), 2, b"ab"))
        # Files start at multiples of up to 32, and the range of a file may include the gap behind it
        self.assertIsNone(verify_unit.padded_data(40, b"ab" + bytes(38), 2, b"ab"))
        self.assertIsNone(verify_unit.padded_data(2, b"ab", 4, b"abcd"))
        self.assertEqual(verify_unit.padded_data(0x58, b"", 0x54, b""), b"")


if __name__ == "__main__":
    unittest.main()
