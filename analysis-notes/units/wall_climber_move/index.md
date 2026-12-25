---
unit: game/wall_climber_move
symbol: fn_801E8C94
status: near-match
score: 0/3
updated: 2026-12-24
levers: []
---

# wall_climber_move

## Summary

Moves of an enemy that climbs walls. Earlier attempts are in [enemies_wallclimber_dialog_countdown](../enemies_wallclimber_dialog_countdown/index.md).

## Attempts

- 2026-12-24: `fn_801E87E0` 6 to 3 differences: `CanHold(hit)` tests material and face in two `if` statements.

## Blockers

- `fn_801E87E0` (3 of 91): retail makes the last comparison in `r3` and copies it to `r11`; ours has it in `r11` at once. An inline function for the comparison with reference parameters gives the copy, but reads the
  vectors again (30 differ). Tried: 45 forms (inline test with `bool` and `int`, limit first, named result). Best idea: the comparison is the return value of an inline method that also makes both products.
- `fn_801E8C94` (11 of 393): `r26` (`hit`/`place` at 280) and `r27` (`normal` at 24) are exchanged, and one store is later. Tried here: 12 forms of `step` and `place`, all worse. Best idea: one more use of the normal, or one instruction
  less in the life of the other address (allocator priority).
- `fn_801E894C` (45 of 210, 3 instructions short): not worked on in this session. Retail keeps the returned address of the probe in `r30` and copies it to `r24`; result 0 is set after the place is copied.
