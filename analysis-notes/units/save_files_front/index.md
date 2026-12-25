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
- 2026-12-24 (2): 32/32. `fn_80045C68` (Seek): `const int base`, `const int position`, and `Smaller` written as `if (a <= b) return a; return b;`. With `a > b ? b : a` the compare is in the
  wrong order (4 to 13 different); without `const` the last `base + offset` is folded away (12 different).
  `fn_80044A4C`: the first fields are set in an inline function (`ResetFirstPart`, INFERRED), up to `unknown56`, one statement for each of the three 1e28 values. The rest stands in the constructor.
  All fields in the inline function: 29 different; none: 49; first nine in one and the ranges in a second function, or the three values as `a = b = c`: 2.

## Blockers

- None.
