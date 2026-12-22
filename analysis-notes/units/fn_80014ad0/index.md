---
unit: game/fn_80014ad0
symbol: __nw__FUiP23x_std_PlacementNewDummy .. fn_80014ADC (3 functions)
status: matched
score: 3/3 functions byte-exact
updated: 2026-12-21
levers: [split]
---

# fn_80014ad0

## Summary

A placement `operator new` and the setter/getter of the handler pointer `lbl_802E7E8C`.

## Attempts

- 2026-12-21: split from [snapshot_effect](../snapshot_effect/index.md) at 0x80014AC8 and promoted, 3/3, DOL SHA-1 OK.
  These functions follow that file's `_GLOBAL_.I` stub, which GCC emits last, so they belong to the next source file
  (possibly the start of `x_string_assign`; not checked).
