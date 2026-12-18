# `fn_80167440` deleting-destructor flag

Retail range: `0x80167440`–`0x80167468` (`0x28` bytes).

The listing in `build/GJXP51/asm/auto_01_8015F238_text.s` masks `r4` with `1`. If the bit is clear, it skips deletion and returns. If set, it calls `__builtin_delete` with the original `r3` pointer, then returns. The C++ implementation in `src/game/fn_80167440.cpp` keeps the same bit test and pointer argument. Existing project sources declare and call `__builtin_delete(void *)` with C linkage.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
