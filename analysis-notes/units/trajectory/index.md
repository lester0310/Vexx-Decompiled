---
unit: game/trajectory
symbol: trajectory
status: matched
score: 2/2
updated: 2026-12-24
levers: []
---

# trajectory

## Summary

The launch speed of a thrown object, 0x800BA00C-0x800BA1C4. Owns .rodata 0x80267524-0x80267598.

## Attempts

- 2026-12-24: 2/2, complete. Split from `actor_collision_response`. Evidence for a file of its own: its constants begin with the strings of `x_debug.hpp`, and those of Actor.cpp begin with the same strings at 0x80267598.
  The file name is INFERRED (from the suggested PS2 name `Trajectory::FindLaunchForPath`).

## Blockers

- None.
