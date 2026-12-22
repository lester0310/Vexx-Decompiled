---
unit: game/box_collision_part
symbol: box_collision_part
status: in-progress
score: 5/9
updated: 2026-12-21
levers: []
---

# box_collision_part

## Summary

0x80130958-0x80131610, 9 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `5/9`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- Code of the four failures is identical; needs `.rodata` 0x802703A0-0x802703D8. Retail has an unused 0.5 at 0x802703C8, just before the constructor's 0.0. A half-size helper creates the 0.5 but one slot late, and changing the named zeros in `fn_801310D0`, `fn_801314F4` and the constructor to literals breaks their code.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
