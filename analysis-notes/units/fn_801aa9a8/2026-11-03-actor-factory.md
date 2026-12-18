# `fn_801AA9A8` actor factory

- Retail range: `0x801AA9A8`–`0x801AA9F0` (`0x48` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801AA9A8`; constructor body `fn_801AA9F0` at `0x801AA9F0`.
- The factory allocates `0x268` bytes with `__nw__FUi`, forwards the resulting pointer and incoming `r4`/`r5`/`r6` values to `fn_801AA9F0`, then returns the constructor's result. The constructor restores `r3` to its `this` pointer before returning.
- Source models the allocator and constructor as raw C-linkage functions. The factory remains `NonMatching` until ProDG output is checked against retail.
