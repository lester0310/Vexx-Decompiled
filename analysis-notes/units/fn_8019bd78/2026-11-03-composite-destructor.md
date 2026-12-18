# `fn_8019BD78` composite actor destructor

The retail listing is `build/GJXP51/asm/game/fn_8019bd78.s`, covering `0x8019BD78` through `0x8019BE10` (`0x98` bytes). It performs the same member cleanup sequence observed in `fn_8019B958` and `fn_8019BBC8`: destroy the list member at `+0x2B0` with flags `2`, destroy the safe actor pointer at `+0x2A4`, clean and release the vector at `+0x274`, then call `__dt__6CActorFv(object, flags)`.

The source implementation is `src/game/fn_8019bd78.cpp`. It remains configured as `NonMatching`; no compiler comparison was run, so byte matching is unverified.
