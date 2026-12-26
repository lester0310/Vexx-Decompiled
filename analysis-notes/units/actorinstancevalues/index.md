# ActorInstanceValues

- **Source:** `src/game/ActorInstanceValues.cpp`
- **Range:** 0x8012658C-0x80126960, 8 functions; .rodata 0x8026EC34-0x8026ED68
- **Status:** Matching, 8/8

## Attempts

- 2026-12-26: rewritten on real classes, no raw offsets are left: real `CActorInstanceValues` on the shared `CActor` and `CLevel`. The library vectors come from `library_vector.hpp`. The file owns its constants now.
