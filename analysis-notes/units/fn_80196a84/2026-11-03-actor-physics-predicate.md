# `fn_80196A84` actor and physics predicate

Retail listing: `build/GJXP51/asm/game/fn_80196a84.s` (`0x80196A84`–`0x80196B10`, `0x8C` bytes).

The function returns `1` immediately when `fn_80178218(actor)` is nonzero. Otherwise it reads the physics pointer at actor `+0x144` and returns `1` if the first word is `0x3F` or `0x40`. A null physics pointer or any other type returns `0`.

`src/game/fn_80196a84.cpp` now expresses this predicate in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
