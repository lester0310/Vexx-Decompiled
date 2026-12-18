# `fn_8019B6E4` related-object update

The retail listing is `build/GJXP51/asm/game/fn_8019b6e4.s`, covering `0x8019B6E4` through `0x8019B77C` (`0x98` bytes).

The function first calls `Update__6CActorFf(actor, delta)`. If `actor + 0x26C` is non-null, it invokes the actor vtable entry at `+0x314` with the signed `this` adjustment at `+0x310`. Only when that method returns nonzero does it reload `actor + 0x26C`, invoke the related object's vtable method at `+0x1C` with adjustment at `+0x18` and arguments `(actor, delta)`, and pass a non-null returned object to `fn_8019B8A0(actor, replacement)`.

The source in `src/game/fn_8019b6e4.cpp` preserves this ordering and pointer reload. It remains `NonMatching`; no compiler comparison was run, so byte matching is unverified.
