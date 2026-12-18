# `fn_801938AC` disabled float setup

Retail range: `0x801938AC`–`0x801938DC` (`0x30` bytes).

The listing in `build/GJXP51/asm/auto_01_8019319C_text.s` loads `lbl_802A7A3C` into `f1`, copies it to `f2`, sets `r4` to zero, and calls `fn_80196F8C` with `r3` unchanged. The helper's signature and flag behavior are established by its listing at `0x80196F8C`; with flag zero, it skips the optional float writes. The implementation in `src/game/fn_801938ac.cpp` forwards the receiver and repeated constant with that disabled flag.

The symbol map identifies `lbl_802A7A3C` as a 4-byte float. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
