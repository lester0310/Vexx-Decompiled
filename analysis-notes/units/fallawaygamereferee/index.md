# FallAwayGameReferee

- **Source:** `src/game/FallAwayGameReferee.cpp`. The file name is from the PS2 build (static variables).
- **Range:** 0x8019C024-0x8019CDCC, 24 functions; `.rodata` 0x8027D59C-0x8027D6B8; `.data` 0x802A7B38-0x802A7B40
- **Status:** Matching, 24/24

## Attempts

- 2026-12-26: joined from 24 units (`fn_8019c024` to `fn_8019cda0`) on real classes. No exception.
  - The list had 11 units up to 0x801F10D4, `minigame_ai_setup` among them. That one lies on the block of `RingsGameAI`.
  - The build compares three method tables with retail: the referee (0x802B5E60) and the platforms (0x802B5B48, 0x802B5830). INFERRED: the name `CTriggeredPlatform`.
  - `RefereePointer` in `fn_8019C594` is a guess of the old piece. It is still needed: a plain cast leaves 19 of 120 instructions different.
