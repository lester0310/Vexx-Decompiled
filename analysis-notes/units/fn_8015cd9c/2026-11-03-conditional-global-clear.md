# `fn_8015CD9C` conditional global clear

Retail range: `0x8015CD9C`–`0x8015CDC4` (`0x28` bytes).

The listing in `build/GJXP51/asm/auto_01_80159BB4_text.s` compares `r4` against `0xFFFFFFFF` and returns on mismatch. It next returns if `r3` is zero. Otherwise, it stores zero to `lbl_8031D078`. The symbol map identifies the global as an 8-byte BSS object, and the function writes its first 32-bit word. The source recovery in `src/game/fn_8015cd9c.cpp` implements those argument conditions and the store.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
