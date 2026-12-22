---
unit: game/fn_8022b8e0
symbol: fn_8022b8e0
status: matched
score: 1/1
updated: 2026-12-22
levers: []
---

# fn_8022b8e0

## Summary

Colour bytes to a vector, returned by value.

## Attempts

- 2026-12-21: Code is byte exact, but the unit stays NonMatching. Its constants at 0x8025C6A8 come from an earlier file while its text sits with the shared inline copies, so giving it that .rodata makes a circular link order and the build stops. A first promotion attempt hid that failure behind an old main.dol. Result: matched, 1/1.
- 2026-12-22: linked and promoted, `1/1`. The status above said "matched" before this, but the unit was still NonMatching.
  The compiler makes one constant itself (the integer-to-float bias), so `extern const` cannot name it. A new
  `"rodata"` entry in `tools/sym_fixups.json` makes `tools/symfix.py` compare the object's constants with the retail
  image at 0x8025C6A8, point the relocations at `lbl_8025C6A8` and `lbl_8025C6B0`, and drop the duplicate section. A wrong
  constant (254.0f) was tried and stops the build.
