# `fn_80193AD4` action dispatch

Retail listing: `build/GJXP51/asm/game/fn_80193ad4.s` (`0x80193AD4`–`0x80193B74`, `0xA0` bytes).

The routine queries `fn_80251790(self + 0x530, 7)`. If that returns zero and `fn_80181D9C(self)` is nonzero, it invokes the callback descriptor at `self + 0x260`, using the descriptor's signed receiver offset at `+0x260` and function pointer at `+0x264`, with event `1`. Otherwise, it checks the word at `self + 0x84C`: zero calls `fn_8017A820(self, 1)`, while nonzero calls `fn_8016A064(self, elapsed)`.

`src/game/fn_80193ad4.cpp` expresses these branches and preserves the float argument for the final call. It remains `NonMatching`; no compiler comparison was run.
