# `fn_801936B4` subobject initialization

Retail listing: `build/GJXP51/asm/game/fn_801936b4.s` (`0x801936B4`–`0x801936F4`, `0x40` bytes).

The routine calls `fn_80251D20` for the embedded subobject at `self + 0x530`, then `fn_80251CE8` for the subobject at `self + 0xA4C`, and finally stores the second argument at `self + 0x288`.

`src/game/fn_801936b4.cpp` now expresses this sequence. It remains `NonMatching`; no compiler comparison was run.
