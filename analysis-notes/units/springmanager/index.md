# SpringManager

- **Source:** `src/game/SpringManager.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800ED4F4-0x800EE2F4; `.rodata` 0x80269D50-0x80269F18
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`spring_manager.hpp`, on `CActor`, with `CSpringSystem` and `CStructuralPoint`); the method table (0x802AE318, 792 bytes) comes from our source. All functions exact, no exception. Clearing a vector and setting the movement of an actor must stay functions with a reference: written in place, two functions get 4 and 2 more instructions. `SpringSystem.cpp` still has its own form of `CSpringSystem`.
