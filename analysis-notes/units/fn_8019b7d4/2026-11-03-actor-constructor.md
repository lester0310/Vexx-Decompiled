# `fn_8019B7D4` actor-derived constructor

The retail listing is `build/GJXP51/asm/game/fn_8019b7d4.s`, covering `0x8019B7D4` through `0x8019B83C` (`0x68` bytes).

The constructor forwards `this` to `__ct__6CActorFv` at `0x800BA1C4`, installs vtable `lbl_802B5510` at offset `0x260`, clears fields at `0x268`, `0x26C`, and `0x270`, and initializes the embedded vector at `0x274` with the second argument's number of zero-valued entries. The vector initialization call is `fn_80252578`; its implementation resets the vector and forwards the count and fill value to `fn_80252404`.

`src/game/fn_8019b7d4.cpp` models these steps and returns the constructed object. The unit remains `NonMatching`; no compiler comparison was run, so byte matching is unverified.
