# `fn_80196720` physics type predicate

Retail listing: `build/GJXP51/asm/game/fn_80196720.s` (`0x80196720`–`0x80196764`, `0x44` bytes).

The function reads the physics pointer at actor `+0x144`. A null pointer returns `0`. Otherwise it returns `1` when the first word of the physics record equals `0x69` or `0x6A`, and `0` for every other value. `src/game/fn_80196720.cpp` now expresses the predicate in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
