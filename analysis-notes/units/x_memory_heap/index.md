---
unit: game/x_memory_heap
symbol: x_memory_heap
status: matched
score: 30/30
updated: 2026-12-22
levers: [unreachable-code, dead-store, ps2-disassembly]
---

# x_memory_heap

## Summary

0x801368EC-0x8013890C, 30 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `28/30`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: `fn_801380B8` matched (`29/30`). Retail has the out-of-memory retry loop of `x_fn_hmalloc` after
  `return x_fn_hmalloc(...)`. It can never run and leaves no instructions, but its two counters keep their stack slots
  (frame 72, not 64) and its loop notes stop the compiler from reusing the null-tested `block`.
- 2026-12-22: matched, `30/30`. `x_MemoryInit` sets `arena_free = 0;` first and gives it `0x7FFFFFFF` after the list
  setup. The compiler deletes the first store, but it still decides the order of two address loads and the registers of
  the bucket loop. The PS2 disassembly gave the order of the other statements; with that order, one sweep of single
  extra stores found it. The heap handle is `volatile` because the Dolphin SDK declares `__OSCurrHeap` that way. The
  approved `.long 1` is in the source.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
