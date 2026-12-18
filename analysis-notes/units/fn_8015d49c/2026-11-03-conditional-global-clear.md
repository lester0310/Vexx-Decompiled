# `fn_8015D49C` conditional global clear

Retail range: `0x8015D49C`–`0x8015D4C4` (`0x28` bytes).

The listing in `build/GJXP51/asm/auto_01_80159BB4_text.s` compares `r4` with `0xFFFFFFFF`, returns on mismatch, then returns if `r3` is zero. Otherwise it stores zero to `lbl_8031D080`. The symbol map identifies this as an 8-byte BSS object; the code writes the first 32-bit word. Existing source `src/game/fn_8015d644.cpp` calls the function with `(1, 0xFFFF)`, matching the active branch and supporting the `(int active, int selector)` signature.

The recovery in `src/game/fn_8015d49c.cpp` implements these conditions and the global store. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
