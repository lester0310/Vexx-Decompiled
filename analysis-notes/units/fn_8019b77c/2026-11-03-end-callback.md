# `fn_8019B77C` end callback

The retail listing is `build/GJXP51/asm/game/fn_8019b77c.s`, covering `0x8019B77C` through `0x8019B7D4` (`0x58` bytes).

It reads an optional related object from `actor + 0x26C`. If non-null, it loads that object's vtable entry at `+0x24`, applies the signed `this` adjustment at `+0x20`, and calls the method with the actor as its second argument. It then always calls `End__6CActorFv(actor)`.

`src/game/fn_8019b77c.cpp` models the conditional dispatch and unconditional actor end call. The unit remains `NonMatching`; no compiler comparison was run, so byte matching is unverified.
