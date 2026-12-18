# `fn_80193F28` threshold callback

Retail listing: `build/GJXP51/asm/game/fn_80193f28.s` (`0x80193F28`–`0x80193FE0`, `0xB8` bytes).

The routine reads a float at `self + 0x144`'s `+0x10`, or `lbl_8027CD20` when that pointer is null. It proceeds when the value is not less than or equal to `lbl_8027CD24`. This condition follows the PowerPC unordered comparison behavior: NaN also proceeds. In the active branch it temporarily clears the word at physics `+0x24`, invokes the callback descriptor at `self + 0x260` using its signed 16-bit `+0x260` receiver offset and function pointer at `+0x264`, passing event `0xD1`, then sets physics `+0x24` to one again when physics exists.

`src/game/fn_80193f28.cpp` expresses these reads, the temporary state change, and callback call in C++. The object remains `NonMatching`; no compiler comparison was run.
