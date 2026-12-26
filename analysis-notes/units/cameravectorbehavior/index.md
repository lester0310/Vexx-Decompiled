---
unit: game/camera_behavior_vector
symbol: CCameraVectorBehavior
status: matched
score: 10/10
updated: 2026-12-22
levers: [inline accessor returns a copy, by-value setter]
---

# camera_behavior_vector

## Summary

`CCameraVectorBehavior` (0x8011A498-0x8011A958), split from `collision_spatial_traversal_suite`. Matched. Shares
`src/game/camera_behaviors.hpp` with `camera_behavior_point_attract`.

## Attempts

- 2026-12-22: matched, 10/10 (DOL SHA-1 OK), with `-mps-float`. Levers:
  - `fn_8011A864` (Setup): a named copy of an inline `Backward()` for the argument, and a setter that takes the result by value. About 60
    other forms swap the two stack slots or read the result through a pointer.
  - `fn_8011A8F0`: `if (a) found = 1; else if (b) found = 1;`. With `a || b` the saved registers differ (17/26).
- The behavior at bit 4 of the camera flags (1476) and the meaning of virtual functions 61 and 100 are inferred, not known.

The source file was `camera_behavior_vector.cpp` until 2026-12-26; it is `CameraVectorBehavior.cpp` now.
- 2026-12-26: the file owns more of its data: .rodata 0x8026DCB0-0x8026DD80 (was 0x8026DCC0-0x8026DD80). `verify_unit.py` -> 10/10 functions, `main.dol` identical.
