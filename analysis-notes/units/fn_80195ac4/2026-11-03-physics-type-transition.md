# `fn_80195AC4` physics type transition

Retail listing: `build/GJXP51/asm/game/fn_80195ac4.s` (`0x80195AC4`–`0x80195B30`, `0x6C` bytes).

The routine acts only when actor byte `+0x6C` is nonzero. It reads the physics pointer at actor `+0x144`; if present and the first word is `0x70`, it writes `0x71` to actor `+0xA38`. It then dispatches callback `1` through the actor vtable at `+0x264`, using the signed `this` adjustment at vtable `+0x260`. The callback runs for any nonzero `+0x6C`, whether or not physics exists or has type `0x70`.

`src/game/fn_80195ac4.cpp` now expresses this flow in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
