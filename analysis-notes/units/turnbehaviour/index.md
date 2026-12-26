---
unit: game/turn_behaviour
symbol: fn_80112A78
status: matched
score: 11/11
updated: 2026-12-23
---

# turn_behaviour

## Summary

CTurnBehaviour turns an actor towards a point or another actor; CTurnInfo holds its settings. Built with -mps-float. Split from
`collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 11/11 (DOL SHA-1 OK). Levers: a separate variable for the new heading, set in both branches of `if
  (isDone)`, gives the done case a block of its own, so GCSE puts `mr r29,r28` there; `float time = m_time;` before the
  subtraction orders the two loads; `CActor* Link()` with a return value orders `addi r3` before `mr r4`.

The source file was `turn_behaviour.cpp` until 2026-12-26; it is `TurnBehaviour.cpp` now.
- 2026-12-26: The class and its nested Info class are shared (own header, behaviour.hpp); the compiler writes the method table (88 bytes, unit TurnBehaviour_table). All functions stay exact.
