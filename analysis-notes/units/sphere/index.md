---
unit: game/sphere_zero
symbol: sphere_zero
status: matched
score: 1/1
updated: 2026-12-22
levers: [plain-store-order]
---

# sphere_zero

## Summary

0x8012ECDC-0x8012ECF8, 1 function. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit, already matching. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: removed the `volatile` pointer that pinned the store order; the center is a chained zero (stored z, y, x), then the radius. `verify_unit.py` -> `1/1`.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)

The source file was `sphere_zero.cpp` until 2026-12-26; it is `sphere.cpp` now.
