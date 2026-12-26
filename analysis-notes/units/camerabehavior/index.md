---
unit: game/camera_behavior
symbol: fn_80115CAC
status: matched
score: 29/29
updated: 2026-12-23
---

# camera_behavior

## Summary

The base class of the camera behaviors (`CCameraBehavior`): strength that blends in and out, countdown to turn on again, and the
wanted position behind the focus actor. 0x80115CAC-0x80117064, `-mps-float`, .rodata 0x8026D440-0x8026D6BC with the property
table. Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 29/29 (DOL SHA-1 OK). 29 of 29 exact. The last one, `SuggestedPosition`, needs the x of its up vector from
  an inline function (`Zero()`): a literal in an inlined body is not `mem/u`, so its load waits for the stores before it. About
  1000 other forms failed. Other levers: the limits 0 and 1 of the strength come from an inline helper, and the color constructor
  stores alpha first.

The source file was `camera_behavior.cpp` until 2026-12-26; it is `CameraBehavior.cpp` now.
