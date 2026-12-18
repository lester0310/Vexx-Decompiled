# `fn_80194060` forwarding wrapper

Retail range: `0x80194060`–`0x80194080` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_80193F24_text.s` saves the link register, calls `fn_8017E934` without modifying `r3`, then restores the link register and returns. The caller uses the function as a callback, and the callee at `0x8017E934` immediately copies `r3` into its receiver register and reads the object at offset `0x58`. The recovered wrapper therefore forwards its `void *self` argument directly to `fn_8017E934`.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
