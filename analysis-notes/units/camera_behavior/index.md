---
unit: game/camera_behavior
symbol: fn_80115CAC
status: near-match
score: 28/29
updated: 2026-12-23
---

# camera_behavior

## Summary

CCameraBehavior, the base of the camera behaviors (0x80115CAC-0x80117064, needs `-mps-float`). The source is
`src/game/camera_behavior.cpp`; it is not split from `collision_channels_actor_physics_suite` yet.

## Attempts

- 2026-12-23: 28 of 29 functions exact. `CCameraBehavior::SuggestedPosition` is one instruction out of order: retail loads the 0.0 of
  the up vector (`lfs f30`) after the reads of `position`, ours before them. In ours the load fills a stall in `sched1` (t=13), so in
  retail it was not ready or the reads were. Ruled out, all at the same 2 lines or worse: 700 combinations of statement forms, 108
  combinations of `+=`, `SetLength` and `Cross` forms, helper functions around the up vector, named constants, and an inline function.
- 2026-12-23: levers of the exact functions. The limits 0 and 1 of the strength come from an inline helper (literals in an inlined body
  load after the store). The color constructor stores alpha first. A zero local is shared by two color parts in `fn_8011657C`.
