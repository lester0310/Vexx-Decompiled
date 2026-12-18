# `fn_801A51B4` constant float getter

- Retail range: `0x801A51B4`–`0x801A51C0` (`0x0C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801A51B4`.
- Retail loads `lbl_8027FCA0` into the float return register and returns. The DOL value is `0x3E2E147B` (`0.17f`).
- Source declares the rodata symbol with C linkage and returns it. The unit remains `NonMatching` pending ProDG compilation and byte comparison.
