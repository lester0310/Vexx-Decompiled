# `fn_80195E1C` physics vector clear

Retail listing: `build/GJXP51/asm/game/fn_80195e1c.s` (`0x80195E1C`–`0x80195E70`, `0x54` bytes). `lbl_8027CDE0` is `0.0f`.

The function ensures actor physics exists via `AddPhysics__6CActorFv(actor)` and clears the three floats at physics offsets `+0x1C`, `+0x20`, and `+0x24`. The C++ implementation is in `src/game/fn_80195e1c.cpp`; it remains `NonMatching` pending compiler comparison.
