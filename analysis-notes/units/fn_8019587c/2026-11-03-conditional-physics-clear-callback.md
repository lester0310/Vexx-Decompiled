# `fn_8019587C` conditional physics clear and callback

Retail listing: `build/GJXP51/asm/game/fn_8019587c.s` (`0x8019587C`–`0x801958E8`, `0x6C` bytes).

If the byte at actor `+0x6C` is nonzero, the routine checks actor `+0x144`. When that physics pointer is nonnull, it clears the word at physics `+0x24`. It then dispatches callback `0x75` through the actor's vtable entry at `+0x264`, adjusting `this` by the signed vtable offset at `+0x260`. If actor `+0x6C` is zero, neither action occurs.

`src/game/fn_8019587c.cpp` now represents this control flow in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
