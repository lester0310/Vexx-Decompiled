# `fn_80193C14` camera and angle setup

The retail listing is `build/GJXP51/asm/game/fn_80193c14.s`, covering `0x80193C14` through `0x80193C78` (`0x64` bytes). It calls `fn_80196F8C(self, 0, value, value)` with `value` from `lbl_802A7A3C`, passes the result of `fn_80197AB0(self)` to `fn_801AB574`, stores `lbl_8027CCF8` at `self + 0x59C`, then normalizes `lbl_8027CCFC` with `x_ModAngle2__Ff` and stores it at `self + 0xE30`.

The source implementation is `src/game/fn_80193c14.cpp`. Configure keeps the unit `NonMatching`; no compiler comparison was run.
