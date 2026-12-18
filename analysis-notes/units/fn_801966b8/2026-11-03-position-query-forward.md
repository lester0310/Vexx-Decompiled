# `fn_801966B8` position query and forward

Retail listing: `build/GJXP51/asm/game/fn_801966b8.s` (`0x801966B8`–`0x80196720`, `0x68` bytes). `lbl_802A7A9C` is `0.25f`.

The function allocates a three-float output on the stack, calls `fn_8017416C(position, actor)` to fill it, then passes the resulting vector and `0.25f` to `fn_801746A0(actor, position, distance)`. The latter signature is also used in `src/game/fn_80189190.cpp`.

`src/game/fn_801966b8.cpp` now expresses this call sequence in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
