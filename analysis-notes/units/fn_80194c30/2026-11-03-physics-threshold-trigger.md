# `fn_80194C30` physics threshold trigger

Retail listing: `build/GJXP51/asm/game/fn_80194c30.s` (`0x80194C30`–`0x80194C80`, `0x50` bytes). The fallback constant `lbl_8027CD80` is `0.0f`.

The function reads the float at `self + 0x144`'s `+0x10`, using zero when the physics pointer is null. It compares that value with `self + 0x2E4` and calls `fn_8017A820(self, 1)` only when the physics value is strictly less. Unordered comparisons do not dispatch, matching ordinary C++ `<` behavior.

`src/game/fn_80194c30.cpp` now expresses the check and call. It remains `NonMatching`; no compiler comparison was run.
