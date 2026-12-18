# `fn_801939D0` vector update wrapper

Retail listing: `build/GJXP51/asm/game/fn_801939d0.s` (`0x801939D0`–`0x80193A00`, `0x30` bytes).

The routine forwards its receiver to `fn_80196F8C` with flag `1` and the same `lbl_802A7A3C` float for both value arguments. The shared routine therefore performs its nested vector writes after its setup call.

`src/game/fn_801939d0.cpp` now expresses the call. It remains `NonMatching`; no compiler comparison was run.
