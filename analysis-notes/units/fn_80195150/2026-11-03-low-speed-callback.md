# `fn_80195150` low-speed callback

Retail listing: `build/GJXP51/asm/game/fn_80195150.s` (`0x80195150`–`0x801951D8`, `0x88` bytes).

The function reads the velocity vector at physics object `+0x1C`, using `m_ZeroVector__6CActor` if actor `+0x114` is null. It computes the three dimensional magnitude with `x_sqrt__Ff` and compares it to `lbl_8027CD98` (`0.01f`). Only when the magnitude is strictly below the threshold does it dispatch the callback stored at the actor's vtable `+0x264`, with `this` adjusted by the signed offset at vtable `+0x260` and argument `0x68` (104).

`src/game/fn_80195150.cpp` now expresses that flow in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
