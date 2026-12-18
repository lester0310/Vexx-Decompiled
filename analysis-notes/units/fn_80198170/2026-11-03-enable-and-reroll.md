# `fn_80198170` enable and reroll

Retail range: `0x80198170`–`0x80198198` (`0x28` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` stores `1` at `self + 0x26C`, then calls `fn_801981A4` with the same receiver. The helper listing immediately following it reads float bounds at `self + 0x4FC` and `self + 0x500`, calls `x_frand__Fff`, and stores the result at `self + 0x270`. The source recovery in `src/game/fn_80198170.cpp` preserves the state flag write and helper call.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
