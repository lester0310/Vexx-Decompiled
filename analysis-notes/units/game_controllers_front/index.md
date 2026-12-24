---
unit: game/game_controllers_front
symbol: game_controllers_front
status: pending
score: 3/4
updated: 2026-12-24
levers: []
---

# game_controllers_front

## Summary

Four small functions (0x80044584-0x80044618).

## Attempts

- 2026-12-24: No change. `fn_800445E0` was measured with `char unused[32]`: exact (the unit is then 4/4); with 24 bytes, 2 instructions differ. Not committed, it needs an approval.

## Blockers

- `fn_800445E0` (3 instructions, 2 different): an empty function that reserves 32 bytes of the stack. Something in it left no instructions; its name and purpose are unknown.
