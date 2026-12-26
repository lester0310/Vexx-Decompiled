---
unit: game/animation_resource_manager
symbol: animation_resource_manager
status: matched
score: 11/11
updated: 2026-12-23
levers: []
---

# animation_resource_manager

## Summary

`CAnimationResourceManager`: loads animation packages. 0x800A9EDC-0x800AA664, built with `-mps-float`. Split out of `scene_effects_swoosh_runtime_suite` on 2026-12-23.

## Attempts

- 2026-12-23: written and split. `verify_unit.py --all` → `11/11` and all gates pass (DOL SHA-1 OK, 0 asm). `Object(Matching)`.
  Details and levers: [note](../scene_effects_swoosh_runtime_suite/2026-12-23-swoosh.md).

The source file was `animation_resource_manager.cpp` until 2026-12-26; it is `AnimationResourceManager.cpp` now.
- 2026-12-26: The compiler writes the method tables of CAnimationResourceManager, TResourceManager and CPAKFileData; the table unit owns the bytes and symfix compares them with retail. Only this file has the pragma for `resource_manager.hpp`. `verify_unit.py --all`: 11 of 11 functions exact.
