# `fn_8015DDC8` player object array reset

The retail listing in `build/GJXP51/asm/game/fn_8015ddc8.s` initializes `r9` to `this + 0x2A0`, then performs eight stores of zero while subtracting four bytes each iteration. The cleared offsets are `0x2A0`, `0x29C`, `0x298`, `0x294`, `0x290`, `0x28C`, `0x288`, and `0x284`.

After the loop it writes `-8` to the word at `this + 0x2A4` and zero to the word at `this + 0x280`. The C++ source now preserves the descending address sequence and the subsequent stores. The object remains `NonMatching`; no byte comparison or dashboard update was performed.
