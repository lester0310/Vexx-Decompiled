# `fn_8019EB9C`, `fn_8019EF50`, and `fn_8019EC54` constant virtual results

The retail listings show `fn_8019EB9C` and `fn_8019EF50` returning integer zero (`li r3, 0; blr`). The data listing `build/GJXP51/asm/auto_04_802A678C_data.s` contains both as function entries, so their source signatures retain an unused member pointer and return `int`.

`fn_8019EC54` loads the 4-byte float `lbl_8027D938` into `f1` and returns. The matching rodata symbol is recorded as a float in `config/GJXP51/symbols.txt`; its data table entry is also present in the same function-pointer listing. The source now returns that value as `float`.

All three objects remain `NonMatching`; no byte comparison or dashboard update was performed.
