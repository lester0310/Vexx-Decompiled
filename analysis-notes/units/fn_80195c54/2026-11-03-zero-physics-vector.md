# `fn_80195C54` zero physics vector

Retail listing: `build/GJXP51/asm/game/fn_80195c54.s` (`0x80195C54`–`0x80195CA8`, `0x54` bytes). `lbl_8027CDCC` is `0.0f`.

The function creates physics through `AddPhysics__6CActorFv(actor)` if actor `+0x114` is null, then clears the three floats at physics offsets `+0x1C`, `+0x20`, and `+0x24`.

`src/game/fn_80195c54.cpp` now expresses these writes in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
