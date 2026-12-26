---
unit: game/camera_behavior_circle
symbol: CCameraCircleBehavior
status: matched
score: 17/17
updated: 2026-12-22
---

# camera_behavior_circle

## Summary

`CCameraCircleBehavior` (0x801175EC-0x8011852C), split from `collision_spatial_traversal_suite`. Matched. Shares `src/game/camera_behaviors.hpp`.

## Attempts

- 2026-12-22: matched, 17/17 (DOL SHA-1 OK), with `-mps-float`. Levers:
  - `offset -= self->Position()` with `const vector3& Position() const` (not `self->m_position`): the operand then does not alias the local.
  - `vector3 offset; offset = F();` and `vector3 offset = F();` give different stack slots (`fn_801181D4`).
  - A helper that negates `z` and then calls an inline `Heading()` reads `x` from the stack and `z` through the pointer (`fn_8011843C`).
  - `fn_80117A20` uses one variable for the radius, the limit and the quotient. Its first clamp needs both operands in variables and `if`/`else`.

The source file was `camera_behavior_circle.cpp` until 2026-12-26; it is `CameraCircleBehavior.cpp` now.
