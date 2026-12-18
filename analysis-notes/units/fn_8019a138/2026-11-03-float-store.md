# `fn_8019A138` float store

Retail range: `0x8019A138`–`0x8019A14C` (`0x14` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` loads `lbl_8027D328` and stores that float at offset zero from the incoming `r3` pointer. The symbol map identifies the label as a 4-byte `.rodata` float. The implementation in `src/game/fn_8019a138.cpp` writes the constant through a `float *` destination.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
