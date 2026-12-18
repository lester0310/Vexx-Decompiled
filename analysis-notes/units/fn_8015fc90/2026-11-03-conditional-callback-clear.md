# `fn_8015FC90` callback state clear

Retail range: `0x8015FC90`–`0x8015FCBC` (`0x2C` bytes).

The listing in `build/GJXP51/asm/auto_01_8015FB00_text.s` passes `(1, 0xFFFFFFFF)` to `fn_8015F858`. That callee's listing in `build/GJXP51/asm/auto_01_8015F238_text.s` returns unless its second argument is `0xFFFFFFFF` and its first argument is nonzero; on this call it clears `lbl_8031D090`. The symbol map identifies the global as a 4-byte BSS word. The implementation in `src/game/fn_8015fc90.cpp` models this wrapper's effect directly.

The callee's standalone source unit is not registered in `configure.py`, so this recovery is kept within the configured wrapper unit. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
