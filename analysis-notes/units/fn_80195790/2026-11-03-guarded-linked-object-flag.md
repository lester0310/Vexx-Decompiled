# `fn_80195790` guarded linked-object flag update

The retail listing in `build/GJXP51/asm/game/fn_80195790.s` loads the pointer at `this + 0x144`. If it is null, the function returns without a store. Otherwise it writes integer `1` to the linked object's word at offset `0x24` and returns.

The source now implements the null guard and the linked-object field update. The object remains `NonMatching`; no byte comparison or dashboard update was performed.
