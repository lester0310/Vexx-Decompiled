import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import symfix  # noqa: E402

SYMBOLS = """lbl_80001000 = .rodata:0x80001000; // type:object size:0x8 align:8 data:double
lbl_80001008 = .rodata:0x80001008; // type:object size:0x4 align:4 data:float
lbl_8000100C = .rodata:0x8000100C; // type:object size:0x4 align:4 data:float
"""
BIAS = struct.pack(">d", 4503599627370496.0)
RETAIL = BIAS + struct.pack(">ff", 255.0, 3.0)


class SharedConstants(unittest.TestCase):
    def match(self, data, offsets=(0, 8, 8)):
        symbols = symfix.rodata_symbols(SYMBOLS, 0x80001000, len(data))
        return symfix.match_rodata(data, 0x80001000, offsets, symbols, RETAIL)

    def test_equal_constants_take_the_retail_names(self):
        data = BIAS + struct.pack(">f", 255.0) + bytes(4)
        self.assertEqual(self.match(data), {0: "lbl_80001000", 8: "lbl_80001008"})

    def test_a_different_constant_is_refused(self):
        with self.assertRaises(ValueError):
            self.match(BIAS + struct.pack(">f", 256.0) + bytes(4))

    def test_data_that_is_not_padding_is_refused(self):
        with self.assertRaises(ValueError):
            self.match(BIAS + struct.pack(">ff", 255.0, 9.0))

    def test_an_address_without_a_symbol_is_refused(self):
        with self.assertRaises(ValueError):
            self.match(RETAIL, (4,))

    def test_retail_image_is_read_by_address(self):
        header = bytearray(0x100)
        struct.pack_into(">I", header, 0x00, 0x100)
        struct.pack_into(">I", header, 0x48, 0x80001000)
        struct.pack_into(">I", header, 0x90, len(RETAIL))
        dol = bytes(header) + RETAIL
        self.assertEqual(symfix.dol_bytes(dol, 0x80001008, 4), struct.pack(">f", 255.0))
        with self.assertRaises(ValueError):
            symfix.dol_bytes(dol, 0x80001008, 16)


if __name__ == "__main__":
    unittest.main()
