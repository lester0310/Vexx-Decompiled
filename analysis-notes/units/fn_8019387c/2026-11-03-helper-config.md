# `fn_8019387C` helper configuration

The retail listing is `build/GJXP51/asm/game/fn_8019387c.s`, covering `0x8019387C` through `0x801938AC` (`0x30` bytes). It forwards `self` in `r3`, sets `enabled` to `1` in `r4`, loads `lbl_802A7A3C` into `f1`, copies the same value to `f2`, then calls `fn_80196F8C`.

This matches the adjacent `fn_8019381C` wrapper except that it selects enabled mode (`1` instead of `0`). Source is in `src/game/fn_8019387c.cpp`; configure keeps the unit `NonMatching`. No compiler comparison was run.
