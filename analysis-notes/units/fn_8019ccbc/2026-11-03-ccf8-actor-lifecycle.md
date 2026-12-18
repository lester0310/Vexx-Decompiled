# `fn_8019CCBC` / `fn_8019CCF8` actor lifecycle

Retail listings in `build/GJXP51/asm/auto_01_801975E8_text.s` show `fn_8019CCBC` calling the `CActor` constructor with its three string arguments, storing `lbl_802B5830` at object offset 0, and returning the object. `fn_8019CCF8` stores the same vtable, then calls the `CActor` destructor with the original flags argument. Recovered both routines and preserved the destructor flag. Both units remain `NonMatching`; no build or byte comparison was run.
