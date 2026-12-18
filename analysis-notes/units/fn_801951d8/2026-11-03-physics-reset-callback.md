# `fn_801951D8` physics reset and callback

Retail listing: `build/GJXP51/asm/game/fn_801951d8.s` (`0x801951D8`–`0x80195254`, `0x7C` bytes). `lbl_8027CD9C` is `0.0f`.

If actor `+0x114` has no physics component, the routine calls `AddPhysics__6CActorFv(actor)`. It then clears the three floats of the physics vector at `+0x1C`, `+0x20`, and `+0x24`. If actor `+0xA34` is nonzero, it calls the callback stored at actor vtable `+0x264`, adjusting the callback `this` pointer by the signed offset at vtable `+0x260` and passing `1`.

`src/game/fn_801951d8.cpp` now expresses this flow in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
