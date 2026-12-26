# VideoActor

- **Source:** `src/game/VideoActor.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800EED68-0x800EF35C; `.rodata` 0x8026A040-0x8026A1B8
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`video_actor.hpp`, on `CActor`); the method table (0x802AE9B8, 792 bytes) comes from our source. All functions exact, no exception. Two strings are used as `&text[0]`: used by name, the compiler writes a second copy of each.
