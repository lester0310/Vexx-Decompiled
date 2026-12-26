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
- 2026-12-25: `char unused[32]` in `fn_800445E0` approved by the project owner and in the source: **4 of 4, complete**, `Object(Matching, ...)`.
- 2026-12-26: `CGameAllocator` (`game_allocator_class.hpp`) found: 0x802A8340 is its method table (56 bytes) and 0x800445DC its `ShowStatistics`. The PS2 build has the same table at the same place, all pure but that one. The compiler writes the table. 4/4.

## Blockers

- None.
