# `fn_801A51CC` constant float getter

- Retail range: `0x801A51CC`–`0x801A51D8` (`0x0C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801A51CC`.
- Retail loads `lbl_8027FCA8` into the float return register and returns. The DOL value is `0x3D8F5C29` (`0.07f`).
- Source declares the rodata symbol with C linkage and returns it. The unit remains `NonMatching` pending ProDG compilation and byte comparison.
