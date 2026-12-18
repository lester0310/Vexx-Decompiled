# `fn_801A3E30`–`fn_801A3E84` float constant getters

Eight consecutive 12-byte retail functions load one `float` from `lbl_8027F9F4` through `lbl_8027FA10` into `f1`, then return. The rodata labels are adjacent 4-byte float objects in `config/GJXP51/symbols.txt`. `auto_03_80271C50_rodata.s` places each function address after a corresponding data label in the same table, consistent with per-entry value getters.

Each source stub returns its corresponding `const float` symbol. All eight routines compile with ProDG 3.9.3 to 12 bytes (`lis`, `lfs`, `blr`) with 2 relocations, matching retail text and relocations exactly. All eight objects are promoted to `Matching`.
