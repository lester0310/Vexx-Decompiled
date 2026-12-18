# `fn_801A043C` indexed safe pointer access

Retail range: `0x801A043C`–`0x801A046C` (`0x30` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` reads a word from `entry + 0x5BC`, multiplies it by `0xC`, adds `0x3D8`, and adds that offset to `self`. It then calls `__opP6CActor__Ct8safe_ptr1Z6CActor`. The accessor's listing in `build/GJXP51/asm/game/safe_ptr_access.s` returns the word at offset `+8` from the passed slot. Thus the function returns the pointer at `self + 0x3D8 + index * 0xC + 8`.

The source recovery in `src/game/fn_801a043c.cpp` implements that access directly and does not add bounds checks absent from retail. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
