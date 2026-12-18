# `fn_80164058` strided word lookup

Retail range: `0x80164058`–`0x80164074` (`0x1C` bytes).

The listing in `build/GJXP51/asm/auto_01_8015F238_text.s` loads a 32-bit index from `self + 4`, shifts it left by three, adds four to `lbl_80276D18`, and loads one word from that address. This is equivalent to `lbl_80276D18[1 + index * 2]` for 32-bit indices. The symbol map and rodata listing identify `lbl_80276D18` as a 0x124-byte rodata object. Its entries contain mixed numeric words and string data, so the recovered function returns the selected raw 32-bit word without asserting a pointer or enum interpretation.

The implementation is in `src/game/fn_80164058.cpp`. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
