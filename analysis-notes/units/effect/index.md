---
unit: game/effect
symbol: effect
status: matched
score: 4/4
updated: 2026-12-21
levers: [iterator-without-copy-ctor, external-member-not-wrapper]
---

# effect

## Summary

0x8012A6E8-0x8012AEDC, 4 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit. `verify_unit.py` -> `3/4`. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: **matched**, `4/4`. `Spawn`: (1) the list iterator has no user copy constructor, so it starts in a register and gets its stack slot last (364/368/372); (2) `operator!=` returns `(node != o.node) ? 1 : 0`; (3) `item` is taken before `SpawnParams` is constructed, and that constructor calls the variables `Clear` (`fn_80226AA8`); (4) the safe pointer `operator=` is declared as the real external member, not as an inline wrapper around it. Owns `.rodata` 0x8026F714-0x8026F718; the unused string after it stays in the data object.
- 2026-12-26: real `CEffect` (`emit_def.hpp`); the big function still has its own forms of the particle and of the list. No raw offsets are left.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)
