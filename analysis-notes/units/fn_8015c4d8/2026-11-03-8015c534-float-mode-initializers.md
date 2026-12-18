# `fn_8015C4D8` and `fn_8015C534` float/mode initializers

The retail listings show both routines writing a 32-bit mode word at object offset `0x84` and a float at `0x7C`:

- `fn_8015C4D8` stores mode `0` and `lbl_802753B4`.
- `fn_8015C534` stores mode `1` and `lbl_802753BC`.

Both labels are listed as float data in `config/GJXP51/symbols.txt`. The source stubs now implement those constant stores. The objects remain `NonMatching`; no byte comparison or dashboard update was performed.
