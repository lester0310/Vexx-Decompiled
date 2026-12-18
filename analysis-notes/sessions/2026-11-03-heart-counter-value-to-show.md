# `CHeartCounter::ValueToShow`

- Target: `0x8015D0D4`, 40 bytes
- Source: `src/game/cheartcounter_valuetoshow.cpp`
- PS2 symbol: `ValueToShow__13CHeartCounterCFv` (12 bytes)
- Retail GameCube body loads `_g_JinxedGame` (`0x802A78DC`), calls
  `fn_801567AC` (`0x801567AC`), restores LR, and returns the callee's `r3`.
- Reconstructed source returns `fn_801567AC(_g_JinxedGame)` with the target
  C-linkage method name.

This is a semantic reconstruction from the retail instructions, not a byte
match claim. The existing object/report still reflect the prior empty stub;
the unit remains `NonMatching` until a fresh ProDG compile and linked
comparison are available.
