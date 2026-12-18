# `fn_80195F0C` physics reset and flag update

Retail listing: `build/GJXP51/asm/game/fn_80195f0c.s` (`0x80195F0C`–`0x80195F74`, `0x68` bytes). `lbl_8027CDE4` is `0.0f`.

The routine ensures actor physics exists, clears the three floats at physics offsets `+0x1C`, `+0x20`, and `+0x24`, calls `fn_801815D8(actor)`, then sets flag bit `0x01000000` in the word at actor `+0x44` (`oris ..., 0x100`).

`src/game/fn_80195f0c.cpp` now expresses this sequence in C++98 and remains `NonMatching`; no compiler comparison or tests were run.
