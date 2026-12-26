# JinxedMiniGameAI

- **Source:** `src/game/JinxedMiniGameAI.cpp`, with the classes in `src/game/minigame_referee.hpp` and `src/game/state_machine.hpp`. The file name is from the PS2 build (static variables).
- **Range:** 0x801F0538-0x801F08D8, 15 functions; `.rodata` 0x80287A04-0x80287AAC
- **Status:** Matching, 15/15

## Attempts

- 2026-12-26: joined from `pad_opponent` and `minigame_ai` on real classes. No exception.
  - The list had `fn_8019a564` here because of its name. It is `CBaseVexxAI::Update` (name corrected) and belongs to `VexxAI.cpp`: slot 2 of the table
    0x802B51C0, which the constructor and the destructor of `CBaseVexxAI` store. `CJinxedMiniGameAI` inherits it.
  - The build compares two method tables with retail: the opponent (0x802D0F08) and `CMiniGameState` (0x802D0EC0).
