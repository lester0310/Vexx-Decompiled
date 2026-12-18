# `fn_8019BBC8` composite actor destructor

The retail listing is `build/GJXP51/asm/game/fn_8019bbc8.s`, covering `0x8019BBC8` through `0x8019BC60` (`0x98` bytes). It confirms the same member offsets and cleanup order as `fn_8019B958`:

1. Set the `+0x2B0` member vtable and destroy that list member with flags `2`.
2. Destroy the safe actor pointer at `+0x2A4` with flags `2`.
3. Set the vector-member vtable at `+0x274`, release its non-null entries with `fn_802525E8`, and free its storage with flags `2`.
4. Call `__dt__6CActorFv(object, flags)`.

The recovered implementation is in `src/game/fn_8019bbc8.cpp`. The unit remains `NonMatching`; no compiler comparison was run, so byte matching is unverified.
