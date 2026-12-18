# `fn_80193B74` field reset and helper configuration

The retail listing is `build/GJXP51/asm/game/fn_80193b74.s`, covering `0x80193B74` through `0x80193BAC` (`0x38` bytes). It clears the word at `self + 0xB0C`, loads `lbl_802A7A3C` into both floating point arguments, and calls `fn_80196F8C(self, 0, value, value)`.

The source is in `src/game/fn_80193b74.cpp`. Configure leaves this unit `NonMatching`; no compiler comparison was run.
