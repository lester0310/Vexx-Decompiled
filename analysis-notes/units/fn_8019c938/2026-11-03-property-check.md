# `fn_8019C938` property check

Retail listing `build/GJXP51/asm/auto_01_801975E8_text.s`, `0x8019C938`–`0x8019C99C`, calls `GetProperty(parser, object, &lbl_8027D638)`. A nonzero result returns 1 immediately; otherwise it calls `fn_8019E804(object, parser)` and returns whether that result is nonzero. Implemented this short-circuit predicate. The property symbol is present in `config/GJXP51/symbols.txt` as a 16-byte object. Unit remains `NonMatching`; no build or byte comparison was run.
