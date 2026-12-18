# `fn_80195D9C` linked actor initializer

Retail listing: `build/GJXP51/asm/game/fn_80195d9c.s` (`0x80195D9C`–`0x80195E14`, `0x78` bytes). `lbl_8027CDD8` is `0.0f`; `lbl_8027CDDC` is `0.5f`.

The function clears floats at `self + 0xADC` and `self + 0xAE0`, links argument r4 through the safe actor pointer at `self + 0xAE4`, and stores argument r5 at `self + 0xAF0`. It then clears the word at `self + 0xA90`, writes `0.5f` at `self + 0xA94`, and dispatches callback `0x36` through the actor vtable, applying its signed `this` adjustment.

`src/game/fn_80195d9c.cpp` now expresses these operations in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
