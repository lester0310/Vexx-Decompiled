# `fn_80196458` rotation and physics reset

Retail listing: `build/GJXP51/asm/game/fn_80196458.s` (`0x80196458`–`0x801964C4`, `0x6C` bytes). `lbl_802A7A3C` is `0.36f`; `lbl_8027CDF4` is `0.0f`.

The function calls `fn_80196F8C(actor, 1, 0.36f, 0.36f)`, creates physics if actor `+0x114` is null, then zeros the floats at physics `+0x1C`, `+0x20`, and `+0x24`. The implementation is in `src/game/fn_80196458.cpp`; it remains `NonMatching` pending compiler comparison.
