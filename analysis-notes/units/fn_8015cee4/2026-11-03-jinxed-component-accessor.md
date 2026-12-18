# `fn_8015CEE4` Jinxed component accessor

Retail range: `0x8015CEE4`–`0x8015CF0C` (`0x28` bytes).

The listing in `build/GJXP51/asm/auto_01_8015CB8C_text.s` loads `_g_JinxedGame` and calls `fn_8015676C`, returning its `r3` result. The callee listing in `build/GJXP51/asm/auto_01_8014358C_text.s` reads `game + 0x178`; if null, it returns null. Otherwise it loads the pointer at `+4` from that component and returns the pointer at `+0x30` from the resulting object. `src/game/fn_8015cee4.cpp` expresses the same pointer path directly, including the observed null check.

The symbol map identifies `_g_JinxedGame` as a 4-byte data object holding a pointer. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
