# `fn_8015EED8` forwarding wrapper

Retail range: `0x8015EED8`–`0x8015EEF8` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_8015CB8C_text.s` saves the link register, calls `fn_800C812C` without changing `r3`, restores the link register and returns. Its function pointer appears in `build/GJXP51/asm/auto_04_802A678C_data.s`. The callee listing in `build/GJXP51/asm/auto_01_800B9FA0_text.s` copies `r3` into its receiver register and reads object fields from it. The source wrapper therefore forwards `void *self` directly to `fn_800C812C`.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
