# ScreenShake

- **Source:** `src/game/ScreenShake.cpp`. INFERRED: the file name, from the class.
- **Range:** `.text` 0x800ECF78-0x800ED4F4; `.rodata` 0x80269C88-0x80269D50
- **Status:** Matching

## Attempts
- 2026-12-26: real class (`screen_shake.hpp`, on `CActor`); the method table (0x802AE000, 792 bytes) comes from our source. All functions exact, no exception. `m_updateOrder` of `CActor` is signed: `Initialize` stores -128 (`li r0,-128`), an unsigned member gives 128 (47 of 48).
