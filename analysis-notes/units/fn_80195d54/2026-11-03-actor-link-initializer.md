# `fn_80195D54` actor link initializer

Retail listing: `build/GJXP51/asm/game/fn_80195d54.s` (`0x80195D54`–`0x80195D9C`, `0x48` bytes). `lbl_8027CDD4` is `0.0f`.

The function receives `self` in r3, the actor to link in r4, and the actor pointer to retain in r5. It clears floats at `self + 0xADC` and `self + 0xAE0`, calls `link__t8safe_ptr1Z6CActorP6CActor(self + 0xAE4, linkedActor)`, and stores the third argument at `self + 0xAF0`.

`src/game/fn_80195d54.cpp` now expresses these operations in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
