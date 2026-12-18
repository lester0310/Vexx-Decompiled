# `fn_801952E4` rotation refresh wrapper

Retail listing: `build/GJXP51/asm/game/fn_801952e4.s` (`0x801952E4`–`0x80195314`, `0x30` bytes). `lbl_802A7A3C` is `0.36f`.

The routine forwards its `self` pointer, enabled flag `0`, and `0.36f` for both float parameters to `fn_80196F8C`. With the flag clear, that routine performs its common `fn_800C2D8C(self)` update and skips the vector writes. `src/game/fn_801952e4.cpp` now expresses the wrapper and remains `NonMatching` pending target compiler comparison.
