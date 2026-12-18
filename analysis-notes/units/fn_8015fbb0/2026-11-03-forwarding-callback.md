# `fn_8015FBB0` forwarding callback

Retail range: `0x8015FBB0`–`0x8015FBD0` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_80159BB4_text.s` saves the link register and calls `fn_80057698` without changing `r3` or `r4`, then restores the link register and returns. The function is present in a method table at `build/GJXP51/asm/auto_04_802A678C_data.s`. The callee listing in `build/GJXP51/asm/auto_01_80052C50_text.s` consumes both registers (`r3` is saved as one input and `r4` as another), so the wrapper forwards both pointer arguments.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
