# `fn_801937D8` vector disable and state flag

Retail listing: `build/GJXP51/asm/game/fn_801937d8.s` (`0x801937D8`–`0x8019381C`, `0x44` bytes).

The function calls `fn_80196F8C(self, 0, lbl_802A7A3C, lbl_802A7A3C)` and then stores `1` at `self + 0xF54`. The shared function's zero flag skips its nested vector writes after its setup call.

`src/game/fn_801937d8.cpp` now expresses the call and field update in retail order. It remains `NonMatching`; no compiler comparison was run.
