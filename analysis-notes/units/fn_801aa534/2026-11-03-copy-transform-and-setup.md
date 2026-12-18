# `fn_801AA534` transform copy and actor setup

- Retail range: `0x801AA534`–`0x801AA578` (`0x44` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801AA534`.
- The routine copies three 32-bit words from the object region at `+0x48` through `+0x50` into `+0x268` through `+0x270`, then calls `Setup__6CActorFv` with the same object pointer and returns.
- Source expresses the bitwise field copy and calls the raw C-linkage `Setup__6CActorFv` symbol. The unit remains `NonMatching` pending ProDG compilation and comparison.
