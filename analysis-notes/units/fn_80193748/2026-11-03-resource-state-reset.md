# `fn_80193748` resource state reset

Retail listing: `build/GJXP51/asm/game/fn_80193748.s` (`0x80193748`–`0x801937D8`, `0x90` bytes).

The function first enables the shared `fn_80196F8C` vector update using `lbl_802A7A3C` for both float values, then stores `lbl_8027CCEC` at `self + 0xAF8`. If `self + 0xA38` is non-null, it calls `fn_800D5944(self)`, reloads the resource pointer from `+0xA38`, clears that field, and moves the pointer to `+0xA3C`. It then calls `fn_801981A4(self)`, clears the word at `+0xA40`, stores `lbl_8027CCF0` at `+0xA44`, and calls `fn_80197A34(self)`.

`src/game/fn_80193748.cpp` follows the retail order, including reloading `+0xA38` after `fn_800D5944`. The unit remains `NonMatching`; no compiler comparison was run.
