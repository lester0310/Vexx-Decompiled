# `fn_8015C54C` callback dispatch

Retail range: `0x8015C54C`–`0x8015C578` (`0x2C` bytes).

The listing in `build/GJXP51/asm/auto_01_80159BB4_text.s` establishes the stack frame and link register, loads `r4` with zero then `0xFFFFFFFF`, loads `r3` with one, calls `fn_8015C384`, restores the link register and returns. The implementation in `src/game/fn_8015c54c.cpp` forwards those exact constants. `fn_8015C384` was recovered from its own retail listing and clears the callback state global for this argument pair.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
