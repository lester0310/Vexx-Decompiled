---
unit: game/actor_tree
symbol: actor_tree
status: in-progress
score: 10/11
updated: 2026-12-21
levers: []
---

# actor_tree

## Summary

0x80126BEC-0x80127114, 11 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `10/11`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `__pp__Q210CActorTree18CConstDeepIteratorFv` (1): retail `mr. r9,r9`, ours `cmpwi r9,0`.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
