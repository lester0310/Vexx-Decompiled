# `fn_8019CA94` / `fn_8019CAE0` actor lifecycle

Retail listings show `fn_8019CA94` calls `__ct__6CActorFPCcPCcPCc_800BA2D4(object, name, geometry, animation)`, stores `lbl_802B5B48` at offset 0, sets offset `0x26C` to 0 and offset `0x278` to 1, then returns object. `fn_8019CAE0` stores the same vtable and calls `__dt__6CActorFv(object, flags)`, preserving the destructor flag. Implemented both lifecycle bodies; each remains `NonMatching`; no build or byte comparison was run.
