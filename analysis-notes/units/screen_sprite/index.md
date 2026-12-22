---
unit: game/screen_sprite
symbol: screen_sprite
status: in-progress
score: 13/15
updated: 2026-12-21
levers: []
---

# screen_sprite

## Summary

0x8012F758-0x8013031C, 15 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `13/15`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `fn_8012F884` (43, register roles; retail does not keep the address of the first view in a register). `fn_801300AC` (29, float store order and colour written through a pointer).

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
