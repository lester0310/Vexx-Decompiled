---
unit: game/level_tail
symbol: level_tail
status: pending
score: 84/84
updated: 2026-12-24
levers: []
---

# level_tail

## Summary

Rear part of Level.cpp (0x80050620-0x80052340). It uses `-mps-float` and shares `src/game/level_tail_types.hpp` with `scene_level_management_suite`.

## Attempts

- 2026-12-24: 81 to 83 of 84. `fn_80051EB4` now builds its path with the real `String` constructor.
- 2026-12-24: `fn_8005191C` 2 to 0: 84 of 84. `damaged = 1;` stands after `TakeDamage`, as in the PS2 code. The same change made `fn_8004EDAC` in `scene_level_management_suite` exact.

## Blockers

