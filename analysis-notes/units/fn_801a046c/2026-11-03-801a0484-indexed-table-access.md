# `fn_801A046C` and `fn_801A0484` indexed table access

The retail listings in `build/GJXP51/asm/game/` share the same index calculation: load the pointer at second argument offset `0x268`, read its word at `0x5BC`, and scale the index by four. The table begins at `this + 0x378`.

- `fn_801A046C` returns `table[index]` in `r3`.
- `fn_801A0484` stores its third argument (`r5`) into `table[index]`.

The source stubs now express the indexed read and write using 32-bit words. Both objects remain `NonMatching`; no byte comparison or dashboard update was performed.
