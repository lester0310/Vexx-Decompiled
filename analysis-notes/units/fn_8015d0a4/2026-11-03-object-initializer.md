# `fn_8015D0A4` object initializer

Retail range: `0x8015D0A4`–`0x8015D0D4` (`0x30` bytes).

The listing in `build/GJXP51/asm/auto_01_80159BB4_text.s` stores the address of `lbl_802B3010` at `self + 0x4C`, then calls `fn_8012FFD8` without changing `r3` or `r4`. The callee listing in `build/GJXP51/asm/auto_01_801236B8_text.s` saves `r3` as its receiver and `r4` as another input. The source implementation in `src/game/fn_8015d0a4.cpp` models the table-pointer store and forwards both parameters.

The symbol map identifies `lbl_802B3010` as a 0x60-byte data object. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
