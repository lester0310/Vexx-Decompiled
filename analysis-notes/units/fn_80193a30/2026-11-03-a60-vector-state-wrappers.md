# `fn_80193A30` and `fn_80193A60` wrappers

Retail listings:

- `build/GJXP51/asm/game/fn_80193a30.s` (`0x80193A30`–`0x80193A60`, `0x30` bytes) calls `fn_80196F8C(self, 1, lbl_802A7A3C, lbl_802A7A3C)`.
- `build/GJXP51/asm/game/fn_80193a60.s` (`0x80193A60`–`0x80193AA4`, `0x44` bytes) calls `fn_80196F8C(self, 0, lbl_802A7A3C, lbl_802A7A3C)`, then writes zero to the word at `self + 0xAC0`.

Both C++ stubs now express those operations. Both objects remain `NonMatching`; no compiler comparison was run.
