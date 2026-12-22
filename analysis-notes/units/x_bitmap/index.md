---
unit: game/x_bitmap
symbol: x_bitmap
status: matched
score: 34/34
updated: 2026-12-22
levers: [rodata-ownership, global-compound-or]
---

# x_bitmap

## Summary

0x80131610-0x801347B0, 34 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `29/34`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-21: **matched**, `34/34`. `fn_801319D8`: write the colour to the global first, then `|= alpha << 28`, as its sibling `fn_80131D00` does. Building the word in a local swaps the operands of the last `or`. `fn_80133140`: `lbl_80270428` was a false symbol inside the 55-entry pixel format table, so it was merged into `lbl_80270420` (0xB30 bytes) and the table is now defined here. Owns `.rodata` 0x80270420-0x80270FD8; `lbl_80270FD4` was cut to 4 bytes.
- 2026-12-22: removed four `volatile` reads of the texel base. They changed nothing. Still `34/34`.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
