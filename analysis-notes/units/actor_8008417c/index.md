# actor_8008417c

- **Source:** `src/game/actor_8008417c.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x8008417C-0x800842C8; `.rodata` 0x80262914-0x802629C0
- **Status:** Matching

## Attempts
- 2026-12-26: real class `CScreenProxy` (`screen_proxy.hpp`, on `CActor`); the method table (0x802AA0F0, 792 bytes) comes from our source. All functions exact, no exception. The "empty string" that `ParseProperty` used is an empty property list, `MemberProperties__12CScreenProxy` (0x80262988). The setting 0x80000 makes an actor update at any distance.
