# `fn_80163ED4` conditional global reset

Retail listing: `build/GJXP51/asm/game/fn_80163ed4.s` (`0x80163ED4`–`0x80163EFC`, `0x28` bytes). It returns unless its second integer argument equals `0xFFFF` and its first argument is nonzero. When both conditions hold, it clears `lbl_8031D0C0`.

`fn_80164024` is a wrapper that calls `fn_80163ED4(1, 0xFFFF)`, so it always takes the clearing path. Retail listing: `build/GJXP51/asm/game/fn_80164024.s` (`0x80164024`–`0x80164050`, `0x2C` bytes).

Both C++ stubs now express the call and state update. Both objects remain `NonMatching`; no compiler comparison was run.
