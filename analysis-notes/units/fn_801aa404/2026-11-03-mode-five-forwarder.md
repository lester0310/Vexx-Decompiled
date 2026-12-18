# `fn_801AA404` mode-five forwarder

- Retail range: `0x801AA404`–`0x801AA428` (`0x24` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, instructions at `0x801AA404`–`0x801AA424`.
- The wrapper saves LR, loads integer argument `5` into `r4`, calls `fn_800D6450` with incoming `r3` unchanged, then restores LR and returns.
- Source declares the raw callee with C linkage and forwards the object pointer with mode `5`. The unit remains `NonMatching`; no ProDG byte comparison has been run.
