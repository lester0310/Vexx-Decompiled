# `fn_80199DD8` two-float initializer

Retail range: `0x80199DD8`–`0x80199DF8` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` loads `lbl_8027D240` and `lbl_8027D244`, then stores them at offsets `0` and `4` from the incoming `r3` pointer. The symbol map identifies both labels as 4-byte `.rodata` floats. The implementation in `src/game/fn_80199dd8.cpp` writes them to consecutive float elements.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
