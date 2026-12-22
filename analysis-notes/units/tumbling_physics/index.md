---
unit: game/tumbling_physics
symbol: tumbling_physics
status: in-progress
score: 6/7
updated: 2026-12-21
levers: []
---

# tumbling_physics

## Summary

0x80129BD0-0x8012A600, 7 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `6/7`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `fn_80129C90` (9): retail copies the argument to f30 before `lfs f1,88(r31); fneg f1,f1`.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
