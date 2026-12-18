# `fn_80196948` append default property

Retail range: `0x80196948`–`0x8019696C` (`0x24` bytes).

The listing in `build/GJXP51/asm/auto_01_80193F24_text.s` sets `r4` to `7` and calls `fn_801978E4`, preserving `r3` as the receiver. The helper listing in `build/GJXP51/asm/auto_01_801975E8_text.s` creates an 8-byte key/value record `{selector, lbl_8027CED8}` and appends it to the vector beginning at `self + 0xA4C`. The symbol map identifies `lbl_8027CED8` as a 4-byte float. The recovered implementation in `src/game/fn_80196948.cpp` forwards the receiver with selector 7.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
