---
unit: game/x_bitmap
symbol: x_bitmap
status: in-progress
score: 29/34
updated: 2026-12-21
levers: []
---

# x_bitmap

## Summary

0x80131610-0x801347B0, 34 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `29/34`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `fn_801319D8` (1): operand order of one `or`. `fn_80133140` (1): names `lbl_80270420+8` where retail names `lbl_80270428`, the same address. Three more have identical code and need `.rodata`.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
