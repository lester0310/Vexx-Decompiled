# `fn_801A852C` float constant getter

Retail range: `0x801A852C`–`0x801A8538` (`0xC` bytes).

The listing in `build/GJXP51/asm/auto_01_801A6F20_text.s` shows `lis` and `lfs` loading `lbl_80280304` into `f1`, followed by `blr`. The symbol map identifies `lbl_80280304` as a 4-byte `.rodata` float object. The recovered implementation in `src/game/fn_801a852c.cpp` returns that constant directly.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
