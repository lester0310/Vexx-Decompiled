---
unit: game/third_person_camera
symbol: CThirdPersonCamera
status: matched
score: 22/22
updated: 2026-12-22
---

# third_person_camera

## Summary

`CThirdPersonCamera` (0x80119140-0x8011A498), split from `collision_spatial_traversal_suite`. Matched. Shares `src/game/camera_behaviors.hpp`.

## Attempts

- 2026-12-22: matched, 22/22 (DOL SHA-1 OK), with `-mps-float`. Levers:
  - `fn_80119140`: the offset must be an unnamed argument (`MoveBy(position, target - self->Position(), ...)`). It then uses the stack slot of the
    earlier temporaries again. As a local of the inline function it gets a slot of its own (about 200 forms, 28 lines different).
  - `fn_80119140`: `const float slowest = 3.0f;` is named in each case but has no use. Only this gives the order of the constants
    (3.0 before 5.0). Every form that passes the name on changes the code (24 to 150 lines different).
  - `fn_8011A054`: all orders of the assignments were compiled in one file; 12 of 1440 are exact.
  - Read the values of the constants in the retail image before you look for a reason for a "second 0.0": it was 0.1.

The source file was `third_person_camera.cpp` until 2026-12-26; it is `ThirdPersonCamera.cpp` now.
