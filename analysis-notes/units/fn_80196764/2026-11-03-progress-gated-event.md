# `fn_80196764` progress-gated actor event

Retail listing: `build/GJXP51/asm/game/fn_80196764.s` (`0x80196764`–`0x80196814`, `0xB0` bytes). The data at `lbl_802A7A04` begins with zero; the following word is a separate adjacent value.

The routine returns immediately when `lbl_802A7A04` is zero. Otherwise it calls `fn_8015664C(_g_JinxedGame)` and `fn_80156668(_g_JinxedGame)`; it continues only when the first result is less than the second. It reads the physics type at actor `+0x144` (treating a null pointer as type zero) and dispatches callback event `1` when the type equals `0x1B`, otherwise event `0x1B`. The callback uses the signed `this` adjustment in the actor vtable at `+0x260` and function pointer at `+0x264`.

`src/game/fn_80196764.cpp` now expresses this flow in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
