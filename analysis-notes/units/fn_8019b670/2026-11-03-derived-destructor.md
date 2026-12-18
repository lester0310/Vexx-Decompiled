# `fn_8019B670` derived actor destructor

The retail listing is `build/GJXP51/asm/game/fn_8019b670.s`, covering `0x8019B670` through `0x8019B6E4` (`0x74` bytes).

The destructor installs the derived vtable at `object + 0x260`. The vector member begins at `object + 0x274`; its begin/end pointers at member offsets `+4` and `+8` are passed to `fn_802525E8`, which invokes the release callback with reason `3` for each non-null entry. `fn_80252244(vector, 2)` then clears and frees the vector backing storage without deleting the vector object. Finally, `__dt__6CActorFv(object, flags)` destroys the base actor.

`src/game/fn_8019b670.cpp` models this order. Configure keeps it `NonMatching`; no compiler comparison was run, so byte matching is unverified.
