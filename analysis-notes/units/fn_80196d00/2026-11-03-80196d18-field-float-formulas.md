# `fn_80196D00` and `fn_80196D18` field float formulas

Both retail functions use `r4` as the data object and return the computed float in `f1`.

- `fn_80196D00` loads `entry + 0x4C`, loads `entry + 0x98`, and returns `field_0x4C + field_0x98 * lbl_8027CE94` using the `fmadds` instruction.
- `fn_80196D18` returns `field_0x4C - field_0x98 * lbl_8027CE98`, with the multiplication followed by subtraction.

The source now implements both formulae in the observed operand order. Their objects remain `NonMatching`; no compiler byte comparison or dashboard update was performed.
