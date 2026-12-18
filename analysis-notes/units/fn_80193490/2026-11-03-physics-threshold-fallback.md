# `fn_80193490` physics threshold fallback

Retail listing: `build/GJXP51/asm/game/fn_80193490.s` (`0x80193490`–`0x801934FC`, `0x6C` bytes).

The second argument supplies a physics pointer at `+0x118`. If present, the routine reads its float at `+0x18`; otherwise it uses `lbl_8027CC74`. It continues only when the value is not less than or equal to that same constant. This formulation preserves the retail unordered-float path, where NaN does not take the `ble` branch. It then calls `fn_80196A84(self)` and calls `fn_80178534(self)` only when that result is zero.

`src/game/fn_80193490.cpp` now expresses this control flow. The unit remains `NonMatching`; no compiler comparison was run.
