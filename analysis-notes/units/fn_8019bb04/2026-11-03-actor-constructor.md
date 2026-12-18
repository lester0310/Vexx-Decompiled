# `fn_8019BB04` actor-derived constructor

The retail listing is `build/GJXP51/asm/game/fn_8019bb04.s`, covering `0x8019BB04` through `0x8019BBC0` (`0xBC` bytes).

The constructor calls `__ct__6CActorFv`, installs `lbl_802B5510`, clears fields at offsets `0x268`, `0x26C`, and `0x270`, and initializes the vector at `0x274` with `count` zero entries. It then installs `lbl_802B51C0`, copies `lbl_8027D594` to offsets `0x288`, `0x28C`, and `0x2A0`, and copies `lbl_8027D598` to `0x290`. It initializes the safe actor pointer at `0x2A4` with null, initializes the vector at `0x2B0`, and sets the indices at `0x2CC` and `0x2D0` to `-1`.

`src/game/fn_8019bb04.cpp` models the observed calls and field writes. The unit remains `NonMatching`; no compiler comparison was run, so byte matching is unverified.
