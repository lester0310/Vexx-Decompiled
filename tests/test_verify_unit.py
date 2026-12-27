"""Regression cases for internal branches in independently shifted functions."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))
import verify_unit  # noqa: E402
from verify_unit import compare_function, parse_section_pointers, resolve_pointers, same_data, split_addend  # noqa: E402


class ShiftedBranchTests(unittest.TestCase):
    def compare(self, target_word, candidate_word, destination, kind='R_PPC_REL14'):
        target_start, candidate_start, size = 0x20, 0x60, 16
        tail = bytes.fromhex('60000000600000004e800020')
        target = bytes(target_start) + target_word.to_bytes(4, 'big') + tail
        candidate = bytes(candidate_start) + candidate_word.to_bytes(4, 'big') + tail
        relocations = {candidate_start: (kind, '.text+0x%x' % destination)}
        return compare_function(target, candidate, {}, relocations,
                                target_start, candidate_start, size)

    def compare_named(self, addend):
        """Retail names the function and an offset; ours is section-relative."""
        tail = bytes.fromhex('60000000600000004e800020')
        target = bytes(0x20) + bytes.fromhex('41820000') + tail
        candidate = bytes(0x60) + bytes.fromhex('41820000') + tail
        return compare_function(target, candidate, {0x20: ('R_PPC_REL14', 'fn_a+0x%08x' % addend)},
                                {0x60: ('R_PPC_REL14', '.text+0x6c')}, 0x20, 0x60, 16,
                                {'fn_a': 0x60}, {'fn_a': 0x20})[0]

    def test_function_relative_destination(self):
        self.assertEqual(self.compare_named(0xc), 4)

    def test_different_function_relative_destination_rejected(self):
        self.assertEqual(self.compare_named(0x8), 3)

    def test_addends_have_a_sign(self):
        self.assertEqual(split_addend('fn_a-0x00000004'), ('fn_a', -4))
        self.assertEqual(split_addend('fn_a+0x210'), ('fn_a', 0x210))
        self.assertEqual(split_addend('fn_a'), ('fn_a', 0))

    def test_shifted_conditional_branch(self):
        self.assertEqual(self.compare(0x4182000c, 0x41820000, 0x6c)[0], 4)

    def test_shifted_unconditional_branch(self):
        self.assertEqual(self.compare(0x4800000c, 0x48000000, 0x6c,
                                      'R_PPC_REL24')[0], 4)

    def test_different_relative_destination_rejected(self):
        self.assertEqual(self.compare(0x4182000c, 0x41820000, 0x68)[0], 3)

    def test_different_condition_rejected(self):
        self.assertEqual(self.compare(0x4182000c, 0x40820000, 0x6c)[0], 3)

    def test_destination_outside_function_not_rebased(self):
        self.assertEqual(self.compare(0x4182000c, 0x41820000, 0x70)[0], 3)

    def test_equal_section_offset_with_different_relative_target_rejected(self):
        tail = bytes.fromhex('60000000600000004e800020')
        target = bytes(0x20) + bytes.fromhex('4182000c') + tail
        candidate = bytes(0x28) + bytes.fromhex('41820000') + tail
        count, _ = compare_function(target, candidate, {},
            {0x28: ('R_PPC_REL14', '.text+0x2c')}, 0x20, 0x28, 16)
        self.assertEqual(count, 3)

    def test_different_branch_opcode_rejected(self):
        self.assertEqual(self.compare(0x4182000c, 0x48000000, 0x6c,
                                      'R_PPC_REL24')[0], 3)


class ShiftedCalleeTests(unittest.TestCase):
    def compare(self, target_ref, candidate_ref, candidate_callee=0x200,
                target_callee=0x100):
        target = bytes.fromhex('480000014e800020')
        candidate = bytes.fromhex('480000014e800020')
        return compare_function(target, candidate,
            {0: ('R_PPC_REL24', target_ref)},
            {0: ('R_PPC_REL24', candidate_ref)}, 0, 0, 8,
            {'callee': candidate_callee}, {'callee': target_callee})[0]

    def test_named_target_and_shifted_section_callee(self):
        self.assertEqual(self.compare('callee', '.text+0x200'), 2)

    def test_named_target_and_wrong_section_callee(self):
        self.assertEqual(self.compare('callee', '.text+0x204'), 1)

    def test_section_target_and_named_shifted_callee(self):
        self.assertEqual(self.compare('.text+0x100', 'callee'), 2)

    def test_section_target_and_wrong_named_callee(self):
        self.assertEqual(self.compare('.text+0x104', 'callee'), 1)

    def test_cross_unit_unknown_callee_not_inferred(self):
        self.assertEqual(self.compare('unresolved', '.text+0x200'), 1)

    def test_unresolved_call_addend_is_not_a_self_call(self):
        self.assertEqual(self.compare('unresolved', '.text+0x0'), 1)


class PointerDataTests(unittest.TestCase):
    """Tables of pointers: compare where each word leads, not its placeholder bytes."""
    symbols = '00000000 l    d  .rodata\t00000000 .rodata\n00000008 g     O .rodata\t00000004 lbl_name\n'
    target = parse_section_pointers('00000000 R_PPC_ADDR32      lbl_name\n', symbols, '.rodata')

    def pointers(self, value):
        return parse_section_pointers('00000000 R_PPC_ADDR32      %s\n' % value, self.symbols, '.rodata')

    def test_label_and_section_offset_are_the_same_place(self):
        self.assertTrue(same_data(bytes(12), bytes([0, 0, 0, 8]) + bytes(8), self.target, self.pointers('.rodata+0x00000008')))

    def test_other_place_or_symbol_fails(self):
        for value in ('.rodata+0x00000004', 'lbl_other', 'lbl_name+0x00000004'):
            self.assertFalse(same_data(bytes(12), bytes(12), self.target, self.pointers(value)))

    def test_plain_bytes_must_still_match(self):
        self.assertFalse(same_data(bytes(12), bytes(11) + b'\1', self.target, self.target))
        self.assertFalse(same_data(bytes(12), bytes(12), self.target, {}))


class CrossSectionPointerTests(unittest.TestCase):
    """A pointer from .data into .rodata may be spelled as a label or as a section offset."""
    kind = 'R_PPC_ADDR32'
    target_places = {'.rodata': ('.rodata', 0), 'lbl_name': ('.rodata', 8), 'lbl_bss': ('.bss', 8)}
    places = {'.rodata': ('.rodata', 0), '.bss': ('.bss', 0)}

    def same(self, target, candidate, good):
        a = resolve_pointers({0: (self.kind,) + target}, self.target_places, good)
        b = resolve_pointers({0: (self.kind,) + candidate}, self.places, good)
        return same_data(bytes(4), bytes(4), a, b)

    def test_same_place_in_a_proven_section(self):
        self.assertTrue(self.same(('lbl_name', 0), ('.rodata', 8), {'.rodata'}))
        self.assertTrue(self.same(('lbl_name', 4), ('.rodata', 12), {'.rodata'}))

    def test_other_offset_fails(self):
        self.assertFalse(self.same(('lbl_name', 0), ('.rodata', 4), {'.rodata'}))

    def test_section_that_is_not_proven_fails(self):
        self.assertFalse(self.same(('lbl_name', 0), ('.rodata', 8), set()))
        self.assertFalse(self.same(('lbl_bss', 0), ('.bss', 8), {'.rodata'}))

    def test_other_section_or_unknown_symbol_fails(self):
        self.assertFalse(self.same(('lbl_name', 0), ('.bss', 8), {'.rodata', '.bss'}))
        self.assertFalse(self.same(('lbl_name', 0), ('other', 8), {'.rodata'}))


class PaddingTests(unittest.TestCase):
    def test_zeros_up_to_the_next_alignment(self):
        self.assertEqual(verify_unit.padded_data(32, b"\1" + bytes(31), 1, b"\1"), b"\1" + bytes(31))

    def test_more_than_padding_is_missing(self):
        self.assertIsNone(verify_unit.padded_data(33, b"\1" + bytes(32), 1, b"\1"))
        self.assertIsNone(verify_unit.padded_data(8, b"\1" + bytes(6) + b"\1", 1, b"\1"))

    def test_address_inside_the_function(self):
        self.assertTrue(verify_unit.same_instruction("__start+0xf0", ".init+0xf0", {"__start": 0}, 0, 0, 0x100))
        self.assertFalse(verify_unit.same_instruction("__start+0xf0", ".init+0xf4", {"__start": 0}, 0, 0, 0x100))
        self.assertFalse(verify_unit.same_instruction("other+0x4", ".init+0x4", {"__start": 0}, 0, 0, 0x100))


if __name__ == '__main__':
    unittest.main()
