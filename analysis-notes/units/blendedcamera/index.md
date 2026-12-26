---
unit: game/blended_camera
symbol: fn_80113518
status: matched
score: 36/36
updated: 2026-12-23
---

# blended_camera

## Summary

The camera that the game shows (`CBlendedCamera`). Behaviors add wanted positions and look-at points with a weight and a priority;
the camera moves to the weighted average with a spring and smooths the look-at point. 0x80113518-0x80115CAC, `-mps-float`, .rodata
0x8026D2E8-0x8026D3D0. Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 36/36 (DOL SHA-1 OK). 36 of 36 exact. Levers: a loop test that calls `size()` again leaves a register copy
  before the loop, a `size` variable does not (`fn_80113C80`). A vector that an inline function returns by value is read through
  the stack pointer, a normal local through its address (`fn_801144EC`, `fn_80114ED4`). `ResetMotion` twice, not `SetAll` twice
  (`fn_801135CC`). `fn_8011399C` has an unused vector in its frame; `spare` stands for it. The divisor 3 of `fn_80114ED4` is a
  function-local `static const`.

The source file was `blended_camera.cpp` until 2026-12-26; it is `BlendedCamera.cpp` now.
