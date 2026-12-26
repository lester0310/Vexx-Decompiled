# ScreenFlash

- **Source:** `src/game/ScreenFlash.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800EC998-0x800ECF78; `.rodata` 0x80269BB8-0x80269C88
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`screen_flash.hpp`, on `CActor`); the method table (0x802ADCE8, 792 bytes) comes from our source. All functions exact, no exception. The value that it sets in the level is `m_opacity`.
