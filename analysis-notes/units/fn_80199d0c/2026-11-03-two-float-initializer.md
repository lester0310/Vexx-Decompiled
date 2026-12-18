# `fn_80199D0C` two-float initializer

Retail range: `0x80199D0C`–`0x80199D2C` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` loads `lbl_8027D20C` and `lbl_8027D210`, then stores them at offsets `0` and `4` from the incoming `r3` pointer. The symbol map identifies both labels as 4-byte `.rodata` floats. The implementation in `src/game/fn_80199d0c.cpp` writes the two values to consecutive float elements.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
