---
unit: game/dynamic_mesh_morph_targets
symbol: dynamic_mesh_morph_targets
status: near-match (code and .rodata exact, vtable blocks the link)
score: 2/2
updated: 2026-12-24
levers: []
---

# dynamic_mesh_morph_targets

## Summary

The morph targets of a dynamic mesh, 0x802046AC-0x8020492C. Owns .rodata 0x80289250-0x80289300.

## Attempts

- 2026-12-24: 2/2, code and .rodata exact. Split from `enemies_world_combat_tail`. Evidence for a file of its own: the constants begin with the strings of `x_debug.hpp`, and the next file begins with the same strings. File name INFERRED.
- An inline constructor in the class is written out here as a separate copy that retail does not have. It is defined in the file of the mesh, the only one that uses it. Not the same unit as `morph_targets`.

## Blockers

- None.

- 2026-12-24: NOT promoted. With our object the image differs: our copy of the vtable (`.gnu.linkonce.d._vt.13CMorphTargets`, 32 bytes) adds to the image. Next step: make the unit own its vtable data range, or declare the class so that this file does not write the vtable, then promote.

The source file was `dynamic_mesh_morph_targets.cpp` until 2026-12-26; it is `MorphTargets.cpp` now.
- 2026-12-26: on the real `Morph::CMorphTargetsBase` of `morph.hpp`, 2/2. The arrays are read with `Iff::readMisc`, which returns `int`: a read function that returns `void` gives 4 bytes too many.

