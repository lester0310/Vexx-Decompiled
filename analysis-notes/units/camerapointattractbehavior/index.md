---
unit: game/camera_behavior_point_attract
symbol: CCameraPointAttractBehavior
status: matched
score: 9/9
updated: 2026-12-22
levers: [argument order, inline accessor returns a copy]
---

# camera_behavior_point_attract

## Summary

`CCameraPointAttractBehavior` (0x80118D9C-0x80119140), split from `collision_spatial_traversal_suite`. Matched.

## Attempts

- 2026-12-22: matched, 9/9 (DOL SHA-1 OK), with `-mps-float`. Levers for `fn_80118D9C` (Update):
  - The weight is the parameter **before** the priority in `fn_801155F8`: retail computes it first.
  - An inline accessor that returns a copy of the position gives stores straight to 8/12/16(r1). By reference, or with a
    plain copy, they go through a pointer (147/162).

The source file was `camera_behavior_point_attract.cpp` until 2026-12-26; it is `CameraPointAttractBehavior.cpp` now.
