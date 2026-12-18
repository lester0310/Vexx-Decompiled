# `fn_801AA9F0` actor constructor

- Retail range: `0x801AA9F0`–`0x801AAA34` (`0x44` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, function body at `0x801AA9F0`.
- The routine calls `fn_80208A08(this)`, stores `lbl_802B92C8` at `this + 0x260`, invokes `fn_801AAA34(this)`, and returns `this`. The three additional arguments passed by the preceding factory are not read in this body.
- `fn_801AAA34` forwards `this` to `fn_800D6450` with mode value `2`.
- Source remains `NonMatching`; ProDG compilation and byte comparison have not been performed.
