---
unit: game/follow_camera_parameters
symbol: fn_80117064
status: matched
score: 3/3
updated: 2026-12-23
---

# follow_camera_parameters

## Summary

Static vectors and the default CFollowCameraParameters. Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 3/3 (DOL SHA-1 OK). exact, 3 of 3, first form. `camera_behavior_follow` and `third_person_camera` now read
  the members of the shared class instead of one label per field, and stay exact.
- 2026-12-26: 0x8026D6F4-0x8026D720 (11 floats that nothing reads) defined at the end of the file: the compiler writes them in front of the literals of the constructor, 37 of 65 instructions of `fn_80117064` equal. Put back.
