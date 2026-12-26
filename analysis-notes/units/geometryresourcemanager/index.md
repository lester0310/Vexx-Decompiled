---
unit: game/geometry_resource_manager
symbol: geometry_resource_manager
status: matched
score: 12/12
updated: 2026-12-23
levers: []
---

# geometry_resource_manager

## Summary

`CGeometryResourceManager`: loads meshes and keeps their arguments. 0x800AA664-0x800AADB0, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `12/12` and all gates pass (DOL SHA-1 OK, 0 asm). `Object(Matching)`.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-swoosh.md).

The source file was `geometry_resource_manager.cpp` until 2026-12-26; it is `GeometryResourceManager.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x802662E4-0x80266404 (was 0x802662E4-0x802663D8). `verify_unit.py` -> 12/12 functions, `main.dol` identical.
- 2026-12-26: The compiler writes the method tables of CGeometryResourceManager and its TResourceManager; the table unit owns the bytes and symfix compares them with retail. `verify_unit.py --all`: 12 of 12 functions exact.
