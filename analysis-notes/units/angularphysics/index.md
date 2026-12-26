---
unit: game/tumbling_physics
symbol: tumbling_physics
status: matched
score: 7/7
updated: 2026-12-21
levers: [cross-jumped-helper-tail, rodata-ownership]
---

# tumbling_physics

## Summary

0x80129BD0-0x8012A600, 7 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `6/7`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: **matched**, `7/7`. `fn_80129C90`: each velocity direction calls the whole limit test through an inline helper (`BounceAxis`), and the compiler merges the two copies. Sharing one tail in the source moved a load above a register copy.
  The property table (`SpinIX`, `SpinMaxSX`, ...) is defined here and confirms the field layout. Constants are literals, so the `volatile` reads are gone. Owns `.rodata` 0x8026F344-0x8026F5B8.
- 2026-12-26: the file owns more of its data: .rodata 0x8026F340-0x8026F5B8 (was 0x8026F344-0x8026F5B8). `verify_unit.py` -> 7/7 functions, `main.dol` identical.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)

The source file was `tumbling_physics.cpp` until 2026-12-26; it is `AngularPhysics.cpp` now.
