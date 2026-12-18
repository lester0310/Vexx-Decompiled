# `fn_8019B8A0` related-object replacement

The retail listing is `build/GJXP51/asm/game/fn_8019b8a0.s`, covering `0x8019B8A0` through `0x8019B91C` (`0x7C` bytes).

The actor's current related-object pointer is at `+0x26C`. If non-null, the function dispatches its vtable callback using the signed `this` adjustment at `+0x20` and function pointer at `+0x24`, with the actor as the callback argument. It then stores the new object at `+0x26C`, preserves the old pointer at `+0x270`, and dispatches the new object's callback using vtable offsets `+0x10` (adjustment) and `+0x14` (function). The new pointer is dereferenced without a null check in the retail listing.

`src/game/fn_8019b8a0.cpp` models both dispatches and pointer updates. The unit remains `NonMatching`; no compiler comparison was run, so byte matching is unverified.
