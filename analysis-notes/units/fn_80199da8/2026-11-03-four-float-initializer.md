# `fn_80199DA8` four-float initializer

Retail range: `0x80199DA8`–`0x80199DD8` (`0x30` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` stores `lbl_8027D238` at destination offset `4`, `lbl_8027D23C` at `8`, and `lbl_8027D234` at `0xC` and then `0`. The symbol map confirms all three labels are 4-byte `.rodata` floats. The implementation in `src/game/fn_80199da8.cpp` preserves the exact four-slot mapping and store order.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
