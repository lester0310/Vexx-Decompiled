---
unit: game/level_tail
symbol: level_tail
status: pending
score: 83/84
updated: 2026-12-24
levers: []
---

# level_tail

## Summary

Rear part of Level.cpp (0x80050620-0x80052340). It uses `-mps-float` and shares `src/game/level_tail_types.hpp` with `scene_level_management_suite`.

## Attempts

- 2026-12-24: 81 to 83 of 84. `fn_80051EB4` now builds its path with the real `String` constructor.

## Blockers

- `fn_8005191C` (74 instructions, 2 different): before the constructor of `DamageInfo`, retail has `li r6,0; addi r3,r1,8`, ours the reverse. Tried: `damaged = 1` before and after, copy initialization, a temporary in the call,
  other types and `...` for the last argument, other return types of the callees. `fn_8004EDAC` in the suite has the same swap, so one lever should fix both. Best idea: another signature or a default argument of the constructor.
- 2026-12-24 (second pass), `fn_8005191C`: 13 types of the last constructor parameter, a one-word class, inline getters for the 0, the 0 set before the loop, 7 return types of `TakeDamage`, and one flipped return type
  for each of 141 declarations: never better than 2.

