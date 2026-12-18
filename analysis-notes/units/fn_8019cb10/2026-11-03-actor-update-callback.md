# `fn_8019CB10` actor update callback

The retail listing is `build/GJXP51/asm/game/fn_8019cb10.s`, covering `0x8019CB10` through `0x8019CBC8` (`0xB8` bytes).

The function takes three actor-update arguments. It checks bit `0x8` in the second actor's flags at `+0x34`. If set, it subtracts the actors' vertical positions at `+0x4C`, normalizes the sign using `lbl_8027D6A8`, and compares the result against `lbl_8027D6AC`. When below the threshold, it clears the first actor's state at `+0x278`, dispatches the callback stored at vtable offset `+0xC4` using the signed `this` adjustment at `+0xC0`, then restores the state to `1`. The base actor update `fn_800C0D70(actor, other, argument)` runs in all cases.

The source in `src/game/fn_8019cb10.cpp` models those memory offsets and dispatch. It remains `NonMatching`; no compiler comparison was run, so this is structural recovery rather than a byte-match claim.
