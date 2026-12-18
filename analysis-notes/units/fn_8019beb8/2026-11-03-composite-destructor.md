# `fn_8019BEB8` composite actor destructor

The retail listing is `build/GJXP51/asm/game/fn_8019beb8.s`, covering `0x8019BEB8` through `0x8019BF50` (`0x98` bytes). It follows the same member destruction sequence as the neighboring destructors `fn_8019B958`, `fn_8019BBC8`, and `fn_8019BD78`:

1. Set the list member vtable and destroy the list at `object + 0x2B0` with flags `2`.
2. Destroy the safe actor pointer at `object + 0x2A4` with flags `2`.
3. Set the vector member vtable, release its non-null entries, and free its backing storage at `object + 0x274` with flags `2`.
4. Call `__dt__6CActorFv(object, flags)`.

`src/game/fn_8019beb8.cpp` models this order. The unit remains `NonMatching`; no compiler comparison was run, so byte matching is unverified.
