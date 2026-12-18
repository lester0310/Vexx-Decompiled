# `fn_801AAA58` actor factory

- Retail range: `0x801AAA58`–`0x801AAAA0` (`0x48` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801AAA58`; constructor body `fn_801AAAA0` at `0x801AAAA0`.
- The factory allocates `0x268` bytes with `__nw__FUi`, forwards the object and incoming `r3`/`r4`/`r5` values to `fn_801AAAA0`, then returns the constructor's `this` pointer. The constructor restores its incoming object pointer to `r3` before returning.
- Source models allocation and construction with C-linkage declarations. The factory remains `NonMatching` until ProDG output is checked.
