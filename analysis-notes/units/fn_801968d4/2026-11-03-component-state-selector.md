# `fn_801968D4` component state selector

Retail listing: `build/GJXP51/asm/game/fn_801968d4.s` (`0x801968D4`–`0x80196948`, `0x74` bytes). `lbl_8027CE28` begins with `0.0f`.

The routine first clears actor float `+0xA60`, initializes selector `1`, and calls `fn_80251790(actor + 0x530, 7)`. It selects `2` only when that query is nonzero, actor word `+0x84C` is nonzero, and actor mode `+0x8AC` is not `2`. It always finishes with `fn_801978E4(actor, selector)`.

`src/game/fn_801968d4.cpp` now expresses this sequence in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
