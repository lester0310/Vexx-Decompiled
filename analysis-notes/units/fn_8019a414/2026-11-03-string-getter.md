# `fn_8019A414` string getter

Retail range: `0x8019A414`–`0x8019A434` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` calls `fn_801931F0` and returns its `r3` value unchanged. The callee listing in `build/GJXP51/asm/auto_01_80182870_text.s` returns the address of `lbl_80277FAC`; the symbol map identifies this as a rodata object. The existing C++ source for `fn_801931F0` declares a `const char *` return, so `src/game/fn_8019a414.cpp` uses the same return type.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
