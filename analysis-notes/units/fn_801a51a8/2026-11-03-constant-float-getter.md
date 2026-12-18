# `fn_801A51A8` constant float getter

- Retail range: `0x801A51A8`–`0x801A51B4` (`0x0C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801A51A8`.
- Retail loads `lbl_8027FC9C` into the float return register and returns. The DOL value at that rodata address is `0x40900000` (`4.5f`).
- Source declares the rodata symbol with C linkage and returns its value. The unit remains `NonMatching` pending a ProDG byte comparison.
