---
unit: game/particle_stat_buffer
symbol: particle_stat_buffer
status: matched
score: 1/1
updated: 2026-12-22
levers: [callee-returns-pointer]
---

# particle_stat_buffer

## Summary

0x8012BD28-0x8012BD70, 1 function. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit, already matching. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: removed the `volatile` pointer that pinned the store order; `memset` returns a pointer, and the two fields are a chained zero. `verify_unit.py` -> `1/1`.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)

The source file was `particle_stat_buffer.cpp` until 2026-12-26; it is `PPStatBuffer.cpp` now.
