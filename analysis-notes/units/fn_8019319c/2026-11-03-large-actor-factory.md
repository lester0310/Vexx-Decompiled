# `fn_8019319C` large actor factory

Retail listing: `build/GJXP51/asm/game/fn_8019319c.s` (`0x8019319C`–`0x801931E4`, `0x48` bytes).

The function receives three pointer arguments, allocates `0x3890` bytes with `__nw__FUi`, and forwards the allocation plus all three arguments to `fn_80167640`. That routine's entry calls the `CActor` base constructor with the same three pointers, and it returns its original `this` pointer, so the factory returns the constructed allocation.

`src/game/fn_8019319c.cpp` now expresses the allocation and constructor call. It remains `NonMatching`; no compiler comparison was run.
