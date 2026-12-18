# `fn_801A98C4` random offset formula

Retail listing: `build/GJXP51/asm/game/fn_801a98c4.s` (`0x801A98C4`–`0x801A9928`, `0x64` bytes).

The function obtains the nonnegative integer from `x_rand__Fv`, converts it to float, scales it by `lbl_80280548` (`1 / 2^31`), multiplies by `lbl_8028054C` (`0.1f`), then adds `lbl_80280550` (`4.0f`). This yields the random offset formula `4.0 + x_rand() * (1 / 2^31) * 0.1`.

`src/game/fn_801a98c4.cpp` expresses the conversion and operation order using the retail constants. The unit remains `NonMatching`; no compiler comparison was run.
