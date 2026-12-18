# `fn_801965B8` action setup

Retail listing: `build/GJXP51/asm/game/fn_801965b8.s` (`0x801965B8`–`0x80196640`, `0x88` bytes). The first float in `lbl_8027CDFC` is `0.0f`; `lbl_802A7A3C` is `0.36f`.

The routine ensures actor physics exists and clears the vector at physics `+0x1C`, `+0x20`, and `+0x24`. It calls `fn_80197400(actor, 4)`, then `fn_80196F8C(actor, 1, 0.36f, 0.36f)`, then `fn_80156708(_g_JinxedGame, 0)`. The helper signatures and game global pointer shape are consistent with declarations/calls in existing recovered sources.

`src/game/fn_801965b8.cpp` now expresses this order in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
