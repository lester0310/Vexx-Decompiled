# `fn_80195254` rotation default setup

Retail listing: `build/GJXP51/asm/game/fn_80195254.s` (`0x80195254`–`0x80195284`, `0x30` bytes). The global `lbl_802A7A3C` in `build/GJXP51/asm/auto_04_802A678C_data.s` is `0.36f`.

This one-argument wrapper passes its `self` pointer, enabled flag `1`, and the same `0.36f` value for both float parameters to `fn_80196F8C`. `src/game/fn_80195254.cpp` now expresses the call. It remains `NonMatching` pending target compiler comparison; no tests were run.
