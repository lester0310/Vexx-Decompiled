# `fn_80196814` component-gated selector

Retail listing: `build/GJXP51/asm/game/fn_80196814.s` (`0x80196814`–`0x801968CC`, `0xB8` bytes). `lbl_8027CE24` is `0.0f`.

The routine starts with selector `0` and queries `fn_80251790(actor + 0x530, 7)`. If the query succeeds, it continues when actor `+0x84C` is nonzero or the physics pointer at `+0x144` has type `0x50` (a null pointer supplies type zero). It then requires actor mode `+0x8AC` to differ from `2`. Under those conditions, it checks the 8-byte-entry range stored at `actor + 0xA4C`; if the range is nonempty and its first word is `7`, it calls `fn_802519C4(actor + 0xA4C)`. It selects `3` regardless of the range contents, then calls `fn_801978E4(actor, selector)` and writes `0.0f` to actor `+0xA74` on every path.

`src/game/fn_80196814.cpp` now expresses this flow in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
