---
unit: game/fog
symbol: fog
status: in-progress
score: 19/22
updated: 2026-12-21
levers: []
---

# fog

## Summary

0x80125B3C-0x8012658C, 22 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `19/22`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `fn_80125E54` (20): register swaps in a vector copy and in colour unpacking. `fn_80125C18` and `ApplyDistanceFogSettings__4CFogCFv` have identical code and need `.rodata`.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
