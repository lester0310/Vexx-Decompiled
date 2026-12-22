---
unit: game/x_math
symbol: x_math
status: in-progress
score: 21/31
updated: 2026-12-21
levers: []
---

# x_math

## Summary

0x80134800-0x801368EC, 31 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `21/31`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `x_sqrt__Ff`, `x_1oversqrt__Ff` and `x_asin__Ff` were hand-written paired-single assembly, so this file cannot be promoted under the no-asm rule. `x_sincos__FfRfRf` (10) is open. Six more have identical code and need `.rodata`.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
