# `fn_8015CFDC` Jinxed component accessor

Retail range: `0x8015CFDC`–`0x8015D004` (`0x28` bytes).

The listing in `build/GJXP51/asm/auto_01_80159BB4_text.s` loads `_g_JinxedGame` and calls `fn_8015678C`, returning its `r3` value. The callee listing in `build/GJXP51/asm/auto_01_8014358C_text.s` reads `game + 0x178`; if that pointer is null, it returns null. Otherwise it loads the pointer at component `+4` and returns the pointer at `+0x38` from the referenced object. The recovery in `src/game/fn_8015cfdc.cpp` follows that access path directly.

The symbol map identifies `_g_JinxedGame` as a 4-byte data object holding a pointer. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
