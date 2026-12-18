# `fn_801AAAA0` actor constructor

- Retail range: `0x801AAAA0`–`0x801AAAE4` (`0x44` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801AAAA0`.
- The routine calls `fn_80208A08(this)`, stores the address of `lbl_802B95E8` at `this + 0x260`, calls `fn_801AAB2C(this)`, and returns `this`. The factory immediately before it passes three additional arguments; this body does not read them.
- `fn_801AAB2C` is a mode-one wrapper around `fn_800D6450` (separately recovered in its source unit).
- This is structural recovery based on the retail disassembly. The unit remains `NonMatching`; ProDG compilation and byte comparison have not been performed.
