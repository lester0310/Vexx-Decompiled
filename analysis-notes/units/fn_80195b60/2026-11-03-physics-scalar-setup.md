# `fn_80195B60` physics scalar setup

Retail listing: `build/GJXP51/asm/game/fn_80195b60.s` (`0x80195B60`–`0x80195BAC`, `0x4C` bytes).

The function creates actor physics through `AddPhysics__6CActorFv(actor)` when actor `+0x114` is null. It copies the float at actor `+0x2C0` into physics `+0x20`, then sets actor word `+0xA6C` to `1`.

`src/game/fn_80195b60.cpp` now expresses this flow in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
