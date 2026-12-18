# `fn_8015EEF8` forwarding callback

Retail range: `0x8015EEF8`–`0x8015EF18` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_8015CB8C_text.s` saves the link register and calls `fn_800C8F28` without modifying `r3` or `r4`, then restores the link register and returns. The callback appears in a function-pointer table in `build/GJXP51/asm/auto_04_802A678C_data.s`. The callee listing in `build/GJXP51/asm/auto_01_800B9FA0_text.s` reads the receiver at `r3 + 0xC0` and copies from its internal data to the pointer in `r4`, supporting receiver and output pointer arguments. The source wrapper forwards both arguments.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
