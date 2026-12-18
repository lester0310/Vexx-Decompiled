# `fn_80197860` conditional offset setter

- Retail range: `0x80197860`–`0x8019787C` (`0x1C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801975E8_text.s`, instructions at `0x80197860`–`0x80197878`.
- Retail tests the second argument. A nonzero value is stored at object offset `+0x83C`; a zero value is replaced by immediate `0x6C` and that is stored at the same offset.
- The source reproduces that conditional store with C++ and remains `NonMatching`; no ProDG byte comparison has been performed.
