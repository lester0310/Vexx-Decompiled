# `fn_801962F4` rotation setup

Retail listing: `build/GJXP51/asm/game/fn_801962f4.s` (`0x801962F4`–`0x8019632C`, `0x38` bytes). `lbl_802A7A3C` is `0.36f`.

The routine writes `0xE0` to actor `+0xA3C`, then calls `fn_80196F8C(actor, 1, 0.36f, 0.36f)`. `src/game/fn_801962f4.cpp` now expresses this order in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
