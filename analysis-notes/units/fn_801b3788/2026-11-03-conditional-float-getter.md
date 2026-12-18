# `fn_801B3788` conditional float getter

The retail listing in `build/GJXP51/asm/game/fn_801b3788.s` reads a pointer from `this + 0x144`, treats a null pointer as value zero, and compares the pointed word with `5`. If equal it returns `lbl_80281EA0`; otherwise it returns the float at `this + 0x59C`. The function is referenced in several function-pointer tables in `build/GJXP51/asm/auto_04_802A678C_data.s`, consistent with a float-returning method.

The source now implements both branches and the null fallback. The object remains `NonMatching`; no byte comparison or dashboard update was performed.
