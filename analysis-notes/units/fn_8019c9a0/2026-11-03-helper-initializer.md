# `fn_8019C9A0` helper initializer

Retail listing `build/GJXP51/asm/auto_01_801975E8_text.s`, `0x8019C9A0`–`0x8019C9F4`, allocates `0x14` bytes and calls `fn_8019C3C8(storage, *(object+0x58))`. It stores the result at receiver offset `0x384`, follows result `+8` then the first pointer to read a float at `+0x4C`, writes that value to receiver offset `0x380`, and returns `fn_8019D450(receiver)`. Implemented this sequence with raw offsets where the data types remain unknown. Unit remains `NonMatching`; no build or byte comparison was run.
