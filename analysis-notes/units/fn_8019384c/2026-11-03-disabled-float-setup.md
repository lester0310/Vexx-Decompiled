# `fn_8019384C` disabled float setup

Retail range: `0x8019384C`–`0x8019387C` (`0x30` bytes).

The listing in `build/GJXP51/asm/auto_01_80182870_text.s` loads `lbl_802A7A3C` into `f1`, copies it to `f2`, sets `r4` to zero, and branches to `fn_80196F8C` with `r3` unchanged. The callee uses `r4` as its enabled flag and only writes the supplied floats when that flag is nonzero. The source implementation in `src/game/fn_8019384c.cpp` forwards the receiver and both copies of the constant with the disabled flag.

The symbol map identifies `lbl_802A7A3C` as a 4-byte float. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
