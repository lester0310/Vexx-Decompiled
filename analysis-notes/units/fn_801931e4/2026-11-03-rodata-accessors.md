# `fn_801931E4` and `fn_801931F0`

Both 12-byte retail functions construct `0x80277FAC` in `r3` and return. The
symbol map identifies that address as `lbl_80277FAC`, a `0x1BC0`-byte rodata
object. Both sources now return that object through a direct C-linkage
reference.

Sources: `src/game/fn_801931e4.cpp` and `src/game/fn_801931f0.cpp`. Both units
remain `NonMatching` until ProDG relocation and linked-byte checks are run.
