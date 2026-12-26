# TimedDebugMessage

- **Source:** `src/game/TimedDebugMessage.cpp`
- **Range:** 0x801240EC-0x80124384, 4 functions; .rodata 0x8026E8A8-0x8026E954
- **Status:** Matching, 4/4

## Attempts

- 2026-12-26: real `CTimedDebugMessage` on the shared `CWidget`, which got the names of 17 more members from `Widget.cpp` and its property table. The five constants after the constructor are there twice: a second constructor is not in the game. No raw offsets are left.
