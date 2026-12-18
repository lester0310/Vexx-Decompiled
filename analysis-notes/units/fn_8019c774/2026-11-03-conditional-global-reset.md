# `fn_8019C774` conditional global reset

The retail listing in `build/GJXP51/asm/game/fn_8019c774.s` returns without changes when the second argument (`r4`) is not `-1` or when the first argument (`r3`) is zero. Otherwise it writes zero to the first word of `lbl_8031E76C`. The symbol map places this object in `.bss` with size eight bytes.

The source now models the two guards and the global word store. The caller `fn_8019CDA0` passes `(1, -1)`, taking the reset path. The object remains `NonMatching`; no byte comparison or dashboard update was performed.
