# `fn_8019B83C` indexed object replacement

The retail listing is `build/GJXP51/asm/game/fn_8019b83c.s`, covering `0x8019B83C` through `0x8019B8A0` (`0x64` bytes).

The function indexes the pointer array stored at object offset `0x278` using the second argument. If the current entry is non-null, it dispatches that object's vtable callback at offsets `+0x0C` (function) and `+0x08` (signed `this` adjustment), passing reason `3`. It then stores the third argument into the indexed slot whether or not the old entry existed.

`src/game/fn_8019b83c.cpp` models this callback and replacement. Configure still registers the unit as `NonMatching`; no target compiler comparison was run, so byte matching remains unverified.
