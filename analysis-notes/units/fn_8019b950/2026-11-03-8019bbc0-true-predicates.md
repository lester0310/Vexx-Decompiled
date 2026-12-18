# `fn_8019B950` and `fn_8019BBC0` constant-true predicates

Both retail listings in `build/GJXP51/asm/game/` contain `li r3, 1; blr`, returning integer true without reading the incoming object pointer. Their entries in `build/GJXP51/asm/auto_04_802A678C_data.s` are stored in vtable-like data tables, so the C declarations retain a single unused member-style pointer argument. The C++ definitions now return `1` and remain configured as `NonMatching`; no byte comparison or dashboard update was made.
