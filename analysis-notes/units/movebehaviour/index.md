---
unit: game/move_behaviour
symbol: fn_8010E164
status: matched
score: 10/10
updated: 2026-12-23
---

# move_behaviour

## Summary

CMoveBehaviour moves an actor to a point or to another actor; CMoveInfo holds its settings. Built with -mps-float. Text
0x8010E164-0x8010F3C0, .rodata 0x8026C958-0x8026CA84. Split from `collision_channels_actor_physics_suite`.

## Attempts

- 2026-12-23: matched, 10/10 (DOL SHA-1 OK). The .rodata starts with an unused 0.0 (`lbl_8026C958`), which was hidden at the end of
  `lbl_8026C8EC` in symbols.txt.

The source file was `move_behaviour.cpp` until 2026-12-26; it is `MoveBehaviour.cpp` now.
- 2026-12-26: The class and its nested Info class are shared (own header, behaviour.hpp); the compiler writes the method table (88 bytes, unit MoveBehaviour_table). All functions stay exact.
