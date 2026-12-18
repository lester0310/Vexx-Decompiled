# `fn_80193A00` vector update wrapper

Retail listing: `build/GJXP51/asm/game/fn_80193a00.s` (`0x80193A00`–`0x80193A30`, `0x30` bytes).

The routine forwards its receiver to `fn_80196F8C`, passing flag `0` and `lbl_802A7A3C` for both float arguments. Since `fn_80196F8C` only writes the nested vector when the flag is nonzero, this wrapper invokes its unconditional setup call without changing those vector components.

`src/game/fn_80193a00.cpp` now expresses the call and remains `NonMatching`; no compiler comparison was run.
