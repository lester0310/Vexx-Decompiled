---
unit: game/x_memory_heap
symbol: x_memory_heap
status: in-progress
score: 28/30
updated: 2026-12-21
levers: []
---

# x_memory_heap

## Summary

0x801368EC-0x8013890C, 30 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `28/30`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).

## Blockers

- `x_MemoryInit` contains a raw `.long 0x1` in its code, so this file cannot be promoted under the no-asm rule. `fn_801380B8` (11): retail has 8 more bytes of stack and reloads the block after its null check.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
