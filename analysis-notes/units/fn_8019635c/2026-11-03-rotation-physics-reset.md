# `fn_8019635C` rotation and physics reset

Retail listing: `build/GJXP51/asm/game/fn_8019635c.s` (`0x8019635C`–`0x801963C8`, `0x6C` bytes). `lbl_802A7A3C` is `0.36f`; `lbl_8027CDF0` is `0.0f`.

The function calls `fn_80196F8C(actor, 1, 0.36f, 0.36f)`, creates physics if actor `+0x114` is null, then zeros the floats at physics `+0x1C`, `+0x20`, and `+0x24`. The implementation is in `src/game/fn_8019635c.cpp`; it remains `NonMatching` pending compiler comparison.
