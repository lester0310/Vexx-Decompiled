# `fn_801A51C0` constant float getter

- Retail range: `0x801A51C0`–`0x801A51CC` (`0x0C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801A51C0`.
- Retail loads `lbl_8027FCA4` into the float return register and returns. The DOL value is `0x41F00000` (`30.0f`).
- Source declares the rodata symbol with C linkage and returns it. The unit remains `NonMatching` pending ProDG compilation and byte comparison.
