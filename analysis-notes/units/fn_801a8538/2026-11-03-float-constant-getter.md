# `fn_801A8538` float constant getter

Retail range: `0x801A8538`–`0x801A8544` (`0xC` bytes).

The listing in `build/GJXP51/asm/auto_01_801A6F20_text.s` loads `lbl_80280308` into `f1` and returns. `config/GJXP51/symbols.txt` identifies the label as a 4-byte `.rodata` float. `src/game/fn_801a8538.cpp` now returns that constant directly.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
