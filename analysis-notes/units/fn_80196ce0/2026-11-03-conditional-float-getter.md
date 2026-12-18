# `fn_80196CE0` conditional float getter

The retail listing in `build/GJXP51/asm/game/fn_80196ce0.s` tests the word at `this + 0x8C4`. When nonzero, it returns the float at `this + 0x930`; when zero, it returns the float at `lbl_8027CE84`.

The C++ source now implements this conditional return. The object remains `NonMatching`; no byte comparison or dashboard update was performed.
