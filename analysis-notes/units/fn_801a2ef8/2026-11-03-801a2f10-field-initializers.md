# `fn_801A2EF8` and `fn_801A2F10` field initializers

The retail listings show the same two stores at fixed object offsets:

- `fn_801A2EF8` writes `0` to the word at `+0x2B0` and `lbl_8027DF88` to the float at `+0x2AC`.
- `fn_801A2F10` writes `1` to the word at `+0x2B0` and `lbl_8027DF8C` to the float at `+0x2AC`.

The two rodata labels are declared as 4-byte float objects in `config/GJXP51/symbols.txt`. Both source stubs now perform the matching initialization. The objects remain `NonMatching`; no byte comparison or dashboard update was performed.
