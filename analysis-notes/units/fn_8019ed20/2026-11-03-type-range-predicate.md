# `fn_8019ED20` type range predicate

The retail body at `build/GJXP51/asm/auto_01_801975E8_text.s`, `0x8019ED20`–`0x8019EDB0`, ignores argument 1 and first checks `fn_80196720(entry)` (which accepts type values `0x69` and `0x6A`). If false, it reads the value pointed to by `entry + 0x144` and checks `0x66`, `0x67`, and `0x68`. Combined, this is true exactly when the pointer is non-null and its first word is in the inclusive range `0x66`–`0x6A`. Implemented that equivalent predicate directly. Unit remains `NonMatching`; no build or byte comparison was run.
