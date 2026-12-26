# FallAwayGameAI

- **Source:** `src/game/FallAwayGameAI.cpp`. The file name is from the PS2 build.
- **Range:** 0x801EF838-0x801F0538, 15 functions; `.rodata` 0x80287928-0x80287A04
- **Status:** Matching, 15/15

## Attempts

- 2026-12-25: joined from `pad_opponent_choice`, `pad_opponent_wait`, `pad_opponent_init` and `pad_opponent_modes`. No exception.
  - `fn_801EF838` was listed with `PlayerClimb.cpp`. Its constants lie behind the header strings of this file, so it belongs here.
