# `fn_8019393C` player transition setup

The retail listing is `build/GJXP51/asm/game/fn_8019393c.s`, covering `0x8019393C` through `0x801939A0` (`0x64` bytes). It calls `fn_80196F8C(self, 1, value, value)` with `value` from `lbl_802A7A3C`, clears the word at `self + 0xF54`, calls `fn_8016A638(self)`, sets `self + 0xA48` to `1`, then calls `fn_8016A2E8(self, 1, self + 0x940)`.

The source in `src/game/fn_8019393c.cpp` preserves the observed call order and pointer argument. The unit remains `NonMatching`; no compiler comparison was run, so byte matching is unverified.
