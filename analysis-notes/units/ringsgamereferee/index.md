# RingsGameReferee

- **Source:** `src/game/RingsGameReferee.cpp`, with the class in `src/game/rings_game_referee.hpp` (its base classes: `minigame_referee.hpp`). The file name is from the PS2 build (a static variable has it).
- **Range:** 0x8019EF88-0x801A0618, 27 functions; `.rodata` 0x8027D948-0x8027DC10; `.data` 0x802A7B68-0x802A7B90
- **Status:** Matching, 27/27

## Attempts

- 2026-12-25: joined from 27 units (`fn_8019ef88` to `fn_801a049c`, `minigame_ring_*`) on real classes. No exception.
  - The list had two files, `RingsGameReferee` (19 functions) and `RingPickup` (2). `CSubtractRingPickup` has no constants of its own, and the static initializer behind it
    calls a function of the referee, so it is one file.
  - The old pieces had seven `do { } while (0)` loops for the register allocation. None is needed:
    - `Update`: index `m_timeOut[number]` each time. GCSE makes the second pointer and the copy of the index that retail has. A pointer variable gives other registers.
    - `NotifyOfPlayerDamage`: three `case` labels, each with its own call. GCC merges the calls for 4 and 7 after the register allocation, but until then they give `this` and
      `player` the uses that they need (8 instead of 7). The order 4, 7, 3 decides the jump targets.
  - `CalculateRingsClosestToPlayers`: asking for a player through a small inline function gives the shape of the inner loop.
  - The build compares both method tables with retail. This found a missing override (`HandleHey` of `CMiniGameReferee`).
  - Retail bug, kept: `IsFree` asks for player i and not j, so two opponents can go for the same ring.
