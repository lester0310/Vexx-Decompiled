# `fn_8019CC80` passenger pointer clear

Retail listing `build/GJXP51/asm/auto_01_801975E8_text.s`, `0x8019CC80`–`0x8019CCB8`, checks whether argument 2 is non-null and equals the pointer at receiver offset `0x26C`; if so, it clears that field. It then always calls `HandlePassengerEmbarks(receiver, argument2)`. Implemented the conditional clear followed by the unconditional call. Unit remains `NonMatching`; no compile or byte comparison was run.
