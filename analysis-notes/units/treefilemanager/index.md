---
unit: game/save_files_front
symbol: save_files_front
status: match
score: 32/32
updated: 2026-12-24
levers: []
---

# save_files_front

## Summary

`CGameSettings`, `CHostInfo`, `CTreeFileManager`, `CLookAheadBuffer` (0x80044A4C-0x80045EFC). `-mps-float` makes no difference here, so the unit does not use it.

## Attempts

- 2026-12-24: 10 to 30 of 32.
- 2026-12-24: `fn_80044A4C` (constructor of `CGameSettings`) 49 to 0: 32 of 32. Two inline functions without parameters hold the constants, and 1e28 is stored in three statements (the PS2 code loads it three times).
- 2026-12-24 (2): 32/32. `fn_80045C68` (Seek): `const int base`, `const int position`, and `Smaller` written as `if (a <= b) return a; return b;`. With `a > b ? b : a` the compare is in the
  wrong order (4 to 13 different); without `const` the last `base + offset` is folded away (12 different).
  `fn_80044A4C`: the first fields are set in an inline function (`ResetFirstPart`, INFERRED), up to `unknown56`, one statement for each of the three 1e28 values. The rest stands in the constructor.
  All fields in the inline function: 29 different; none: 49; first nine in one and the ranges in a second function, or the three values as `a = b = c`: 2.
- 2026-12-24 (3): **complete**, `Object(Matching, ...)`, owns .rodata 0x80259A5C-0x80259C80 and .data 0x802A4A30-0x802A4A50. Three original files are joined here (each starts with the strings of `x_debug.hpp`).
  The "Big File!" report comes after all other strings in retail: a named constant defined at the end of the file. 0x80259C80-0x80259CF0 are the header strings of `history` (not owned yet).

## Blockers

- None.
- 2026-12-26: `save_files_front` was split into its original files: `GameSettings`, `HostInfo` and `TreeFileManager`. The string block of each file gives the borders. All functions stay exact.
