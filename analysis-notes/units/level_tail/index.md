---
unit: game/level_tail
symbol: level_tail
status: match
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
- 2026-12-24 (2): 84/84. `fn_8005191C` exact: creating the `DamageInfo` and `TakeDamage` stand in an inline function that returns 1 (`damaged = Hurt(...)`, name INFERRED).
  The same function without the result (`damaged = 1; Hurt(...)`) leaves the two swapped instructions.
- 2026-12-24 (3): **complete**, `Object(Matching, ...)`, without a .rodata range: its constants lie between those of the front part (0x8025A210, A260, A37C, A38C, A3AC, A494), so it reads them by label.

## Blockers

- None for this unit. Plan for Level.cpp as one unit:
  1. Parts: `scene_level_management_suite` (0x80046F80-0x80050620), `level_tail` (0x80050620-0x80052340), and from `level_fragments_suite` 0x80052340-0x80052670, whose last function `fn_80052644` is the `_GLOBAL_.I`
     of the file. Check whether 0x80052670-0x80052C50 is a file of its own. The joined object then makes `_GLOBAL_.I` itself.
  2. Ranges: .text 0x80046F80-0x80052670, .rodata 0x80259E00-0x8025A498, .data 0x802A4A60-0x802A4A70, .bss 0x80303A04-0x803078D0, and the `.ctors` word of `fn_80052644`.
  3. The functions of this part are late inline functions (their code comes after the static initializer): strings are written where they are parsed, floats when they are emitted. In the joined file
     put `LoadActorTypes` after `ParseNextActor` ("Loading actor library", 0x8025A210), and `fn_80051E0C` and `SetDeity` after `fn_8004F234` (0x8025A37C, 0x8025A38C).
  4. Open: 7 functions of the suite (list in its index.md), and 1e30 and 0.0 at 0x8025A48C-0x8025A494, which nothing reads. They stand between the constants of the static initializer and those of `fn_80050F80`,
     so they belong to a stripped late inline function. A named constant comes too early there; try the label method first (own .rodata up to 0x8025A48C), otherwise it needs a `.stripped` approval.
- `fn_8005191C` (74 instructions, 2 different): before the constructor of `DamageInfo`, retail has `li r6,0; addi r3,r1,8`, ours the reverse. Tried: `damaged = 1` before and after, copy initialization, a temporary in the call,
  other types and `...` for the last argument, other return types of the callees. `fn_8004EDAC` in the suite has the same swap, so one lever should fix both. Best idea: another signature or a default argument of the constructor.
- 2026-12-24 (second pass), `fn_8005191C`: 13 types of the last constructor parameter, a one-word class, inline getters for the 0, the 0 set before the loop, 7 return types of `TakeDamage`, and one flipped return type
  for each of 141 declarations: never better than 2.

