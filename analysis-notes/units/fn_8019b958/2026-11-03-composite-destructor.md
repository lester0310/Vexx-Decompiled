# `fn_8019B958` composite actor destructor

The retail listing is `build/GJXP51/asm/game/fn_8019b958.s`, covering `0x8019B958` through `0x8019B9F0` (`0x98` bytes).

Destruction order from the listing:

1. Install the vtable at `object + 0x260` for the `+0x2B0` list member, then destroy that member with `fn_80252660(..., 2)`.
2. Destroy the safe actor pointer at `object + 0x2A4` with flags `2`.
3. Install the base-derived vtable at `object + 0x260`, release every non-null pointer in the vector at `object + 0x274` via `fn_802525E8`, and free its backing storage with `fn_80252244(..., 2)`.
4. Call `__dt__6CActorFv(object, flags)`.

`src/game/fn_8019b958.cpp` follows this order. The safe pointer's destructor is declared with the existing declaration-only alias pattern, since its raw symbol spelling is not a valid C++ identifier. Configure keeps the unit `NonMatching`; no compiler comparison was run, so byte matching is unverified.
