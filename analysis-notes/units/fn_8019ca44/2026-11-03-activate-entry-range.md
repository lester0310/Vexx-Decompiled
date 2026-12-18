# `fn_8019CA44` activate entry range

Retail listing `build/GJXP51/asm/auto_01_801975E8_text.s`, `0x8019CA44`–`0x8019CA90`, loads begin and end pointers from receiver offsets `+0x8` and `+0xC`, iterates in `0x18`-byte steps, reads the actor pointer at each entry’s first word, and calls `SetActive(actor, 1)`. Implemented the loop with those exact offsets and stride. Unit remains `NonMatching`; no build or byte comparison was run.
