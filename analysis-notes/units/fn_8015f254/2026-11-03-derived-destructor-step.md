# `fn_8015F254` derived destructor step

Retail range: `0x8015F254`–`0x8015F284` (`0x30` bytes).

The listing in `build/GJXP51/asm/auto_01_8015F238_text.s` stores the address of `lbl_802B3730` at `self + 0x260`, then calls `fn_800E0718` with the same `r3`. The callee listing in `build/GJXP51/asm/auto_01_800D6E6C_text.s` stores a base table pointer at the same offset and calls `__dt__6CActorFv`, identifying the inherited destructor chain. The source implementation in `src/game/fn_8015f254.cpp` preserves the derived-table store and delegates to that base cleanup routine.

The symbol map identifies `lbl_802B3730` as a data object. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
