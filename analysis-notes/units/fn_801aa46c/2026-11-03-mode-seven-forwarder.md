# `fn_801AA46C` mode-seven forwarder

- Retail range: `0x801AA46C`–`0x801AA490` (`0x24` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, instructions at `0x801AA46C`–`0x801AA48C`.
- Retail saves LR, passes its incoming `r3` object pointer and integer mode `7` to `fn_800D6450`, restores LR, and returns.
- Source expresses this call with a C-linkage declaration for the raw callee. The unit remains `NonMatching`; compiled bytes have not been compared.
