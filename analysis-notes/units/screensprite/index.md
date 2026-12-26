---
unit: game/screen_sprite
symbol: screen_sprite
status: matched
score: 15/15
updated: 2026-12-22
levers: [external-member-not-wrapper, load-waits-for-store, rodata-ownership]
---

# screen_sprite

## Summary

0x8012F758-0x8013031C, 15 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `13/15`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: **matched**, `15/15`. `fn_8012F884`: `view` declares its real external constructor and destructor instead of inline wrappers (`_._4view` is mapped to `fn_8001166C` in `tools/sym_fixups.json`), there is no reference to the saved view, and entries are read through an element accessor. `fn_801300AC`: removed the `volatile` byte writes. Plain stores in member order match when the zero is the mutable `lbl_802702F0` and the first two ints are plain (non-member) stores, because the constant loads then have to wait for them. The color bytes are signed. Owns `.rodata` 0x802702B8-0x802702C8.
- 2026-12-22: `SetPosition`, `SetScale` and `SetUV` store the `Sprite` members in argument order. No `volatile` is needed. Still `15/15`.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)

The source file was `screen_sprite.cpp` until 2026-12-26; it is `ScreenSprite.cpp` now.
