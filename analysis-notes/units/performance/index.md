---
unit: game/performance
symbol: performance
status: in-progress
score: 16/21
updated: 2026-12-21
levers: []
---

# performance

## Summary

0x80127848-0x80129BD0, 21 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `16/21`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `fn_80127D08` (34), `fn_801282E4` (11, safe-pointer copy in r28/r29/r30), `fn_80129590` (15, order of immediates). `fn_80127848` and `fn_801288DC` have identical code and need `.rodata`.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
