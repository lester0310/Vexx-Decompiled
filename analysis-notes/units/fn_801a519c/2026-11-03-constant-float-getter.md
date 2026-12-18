# `fn_801A519C` constant float getter

- Retail range: `0x801A519C`–`0x801A51A8` (`0x0C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, lines 149–153.
- The function loads `lbl_8027FC98` into the float return register and returns. The DOL stores `0x40800000` (`4.0f`) at that rodata address.
- Source declares the rodata symbol with C linkage and returns its value. It remains `NonMatching` until ProDG output is checked.
