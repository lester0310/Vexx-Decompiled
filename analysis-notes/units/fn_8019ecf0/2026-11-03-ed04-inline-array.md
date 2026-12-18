# `fn_8019ECF0` and `fn_8019ED04` inline array access

Retail listing `build/GJXP51/asm/auto_01_801975E8_text.s` shows `fn_8019ECF0` forms the indexed base with `addi r3,r3,0x2b4`, then loads `values[index]`; `fn_8019ED04` uses the same inline base, loads the selected word, adds argument 3, and stores it back. The C++ previously loaded a pointer from offset `0x2B4`, adding an extra indirection absent from the retail instructions. Both accessors now index inline storage at receiver offset `0x2B4`. The units remain `NonMatching`; no compilation or byte comparison was performed.
