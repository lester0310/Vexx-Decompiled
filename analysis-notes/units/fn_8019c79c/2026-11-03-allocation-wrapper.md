# `fn_8019C79C` allocation wrapper

Retail listing `build/GJXP51/asm/auto_01_801975E8_text.s`, `0x8019C79C`–`0x8019C7C0`, allocates `0x390` bytes with `__nw__FUi`, then tail-calls `fn_8019C854` with the allocation result in r3. The C++ now returns the initializer’s result directly. Unit remains `NonMatching`; no compile or byte comparison was run.
