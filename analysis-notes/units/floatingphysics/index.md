---
unit: game/floating_physics
symbol: floating_physics
status: matched
score: 3/3
updated: 2026-12-22
levers: [plain-store-order]
---

# floating_physics

## Summary

0x8012A600-0x8012A6E8, 3 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit, already matching. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: `fn_8012A600`: removed the `volatile` pointer that pinned the store order; plain stores in the order 4, 0xC, 8, 0x10, 0x14, 0x18. `verify_unit.py` -> `3/3`.
- 2026-12-26: the shared `CFloatingPhysics`, which got five member names from its property table. No raw offsets are left.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)

The source file was `floating_physics.cpp` until 2026-12-26; it is `FloatingPhysics.cpp` now.
