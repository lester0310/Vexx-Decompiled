# `fn_80195E70` conditional callback

Retail listing: `build/GJXP51/asm/game/fn_80195e70.s` (`0x80195E70`–`0x80195EB8`, `0x48` bytes).

If actor word `+0xA34` is nonzero, the routine dispatches argument `1` through the callback at the actor vtable's `+0x264` entry, adjusting `this` by the signed offset at vtable `+0x260`. Otherwise it returns without side effects.

`src/game/fn_80195e70.cpp` now expresses this branch in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
