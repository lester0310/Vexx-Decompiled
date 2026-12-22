---
unit: game/random_pick_anim_link
symbol: random_pick_anim_link
status: in-progress
score: 13/14
updated: 2026-12-21
levers: []
---

# random_pick_anim_link

## Summary

0x8013031C-0x80130958, 14 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `13/14`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `fn_8013031C` (12): register names only. 140+ forms of the random index tried.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
