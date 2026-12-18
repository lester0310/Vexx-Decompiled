# `fn_80195428` conditional actor dispatch

Retail listing: `build/GJXP51/asm/game/fn_80195428.s` (`0x80195428`–`0x80195498`, `0x70` bytes).

When actor `+0xD30` is zero, the routine clears bit `0x01000000` in the flags word at `+0x44`, then calls the callback at the actor vtable's `+0x264` entry with the adjusted `this` pointer from the signed offset at `+0x260` and argument `30`. The `rlwinm` mask (`MB=8`, `ME=6`) preserves every flag except that bit. When `+0xD30` is nonzero, it calls `fn_8016D960(actor)` followed by `fn_8017E384(actor)`.

`src/game/fn_80195428.cpp` now expresses both branches in C++98 and remains `NonMatching`; no target compiler comparison or tests were run.
