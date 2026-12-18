# `fn_80193BAC` field set and helper configuration

The retail listing is `build/GJXP51/asm/game/fn_80193bac.s`, covering `0x80193BAC` through `0x80193BE4` (`0x38` bytes). It sets the word at `self + 0xA70` to `1`, then calls `fn_80196F8C(self, 1, value, value)` with `value` loaded from `lbl_802A7A3C`.

The recovered source is `src/game/fn_80193bac.cpp`. Configure retains `NonMatching`; no compiler comparison was run.
