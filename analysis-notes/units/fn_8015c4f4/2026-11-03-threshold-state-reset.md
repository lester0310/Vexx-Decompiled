# `fn_8015C4F4` thresholded state reset

Retail listing: `build/GJXP51/asm/game/fn_8015c4f4.s` (`0x8015C4F4`–`0x8015C534`, `0x40` bytes). `lbl_802753B8` is `0.0f` in the retail rodata.

When the second argument is zero and the float at `self + 0x7C` is greater than zero, the function returns without changing state. Otherwise it clears the word at `+0x84`, sets the word at `+0x80` to one, and writes zero to the float at `+0x7C`. The PowerPC unordered comparison also falls through to the reset, matching C++ `NaN > 0.0f` being false.

`src/game/fn_8015c4f4.cpp` now expresses this behavior. The unit remains `NonMatching`; no compiler comparison was run.
