# `fn_8019381C` enabled float setup

Retail range: `0x8019381C`–`0x8019384C` (`0x30` bytes).

The listing in `build/GJXP51/asm/auto_01_801937D8_text.s` loads `lbl_802A7A3C` into `f1`, copies it to `f2`, sets `r4` to `1`, and branches to `fn_80196F8C`, preserving `r3` as the receiver. The callee listing in `build/GJXP51/asm/auto_01_80196F8C_text.s` confirms the signature `(self, enabled, first, second)` and, when enabled, writes `first` to the nested object fields at `+8` and `+0x10`, and `second` at `+0xC`.

The source recovery in `src/game/fn_8019381c.cpp` forwards the receiver, enabled flag, and repeated constant. The symbol map identifies `lbl_802A7A3C` as a 4-byte float. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
