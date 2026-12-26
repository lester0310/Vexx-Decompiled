---
unit: game/camera_behavior_path
symbol: CCameraPathBehavior
status: matched
score: 13/13
updated: 2026-12-22
---

# camera_behavior_path

## Summary

`CCameraPathBehavior` (0x8011852C-0x80118D9C), split from `collision_spatial_traversal_suite`. Matched. Shares `src/game/camera_behaviors.hpp`.

## Attempts

- 2026-12-22: matched, 13/13 (DOL SHA-1 OK), with `-mps-float`. Levers:
  - The path follower is read with four forms of one accessor (null test inline or through `HasNoMotion()`, member direct or through a nested accessor).
    A nested accessor (`m_motion->Follower()`) keeps the two branches apart until after register allocation, which puts the pointer in `r3`.
  - `const float fastest = 10.0f;` before an `if` chain moves the address of the constant into the first block.

The source file was `camera_behavior_path.cpp` until 2026-12-26; it is `CameraPathBehavior.cpp` now.
