# `fn_80198054` selected float store

The retail listing in `build/GJXP51/asm/game/fn_80198054.s` tests the second argument in `r4`. A nonzero value selects `lbl_8027CF10`; zero selects `lbl_8027CF14`. It stores the selected float at `this + 0x82C` and returns.

The source now implements the two-way selection and store. The object remains `NonMatching`; no byte comparison or dashboard update was performed.
