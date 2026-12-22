---
unit: game/game_language_settings
symbol: game_language_settings
status: in-progress
score: 5/6
updated: 2026-12-21
levers: []
---

# game_language_settings

## Summary

0x80123B10-0x80124038, 6 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `5/6`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `fn_80123C10` (34 differing words): static init of config objects; probably needs the real constructors.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
