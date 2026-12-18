# `fn_801935F4` float selection and linked word copy

The retail listing in `build/GJXP51/asm/game/fn_801935f4.s` performs these operations in order:

1. Store the input float (`f1`) at `this + 0xB00`.
2. Compare it with `lbl_8027CCA0`; store `lbl_8027CCA4` at `this + 0xAFC` on equality, otherwise store `lbl_8027CCA0`.
3. Load the pointer at `this + 0x58`, then copy its word at `+0x188` into `this + 0xB04`.

The source now implements those operations and preserves the selected constant logic. The object remains `NonMatching`; no compiler byte comparison or dashboard update was performed.
