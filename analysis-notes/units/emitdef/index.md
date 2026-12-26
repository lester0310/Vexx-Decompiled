---
unit: game/particle_emitter_base
symbol: particle_emitter_base
status: matched
score: 4/4
updated: 2026-12-22
levers: [plain-store-order]
---

# particle_emitter_base

## Summary

0x8012AEDC-0x8012B0B4, 4 functions. Split from `fog_debug_fonts_spatial_trees_suite` on 2026-12-21.

## Attempts

- 2026-12-21: split into its own unit, already matching. Earlier history is in
  [the old unit's notes](../fog_debug_fonts_spatial_trees_suite/index.md).
- 2026-12-22: `fn_8012AFD0`: removed the `volatile` pointer that pinned the store order; plain stores in field order. `verify_unit.py` -> `4/4`.
- 2026-12-26: real `CEmitDef` (`emit_def.hpp`), which `LoadParticle.cpp` shares. The table of the shapes is source now. No raw offsets are left.

## Blockers

None.

## Sources

- [File boundaries](../../sessions/2026-12-21-fog-suite-file-boundaries.md)

The source file was `particle_emitter_base.cpp` until 2026-12-26; it is `EmitDef.cpp` now.
