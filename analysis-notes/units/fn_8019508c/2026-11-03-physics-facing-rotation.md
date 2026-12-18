# `fn_8019508C` physics facing rotation

Retail listing: `build/GJXP51/asm/game/fn_8019508c.s` (`0x8019508C`–`0x80195150`, `0xC4` bytes).

The routine takes its direction vector from the physics object at actor `+0x114`, offset `+0x1C`, or from `m_ZeroVector__6CActor` when the physics pointer is null. It sets the vector's Y component from `lbl_8027CD94` (retail data is `0.0f`). The base angles come from `BuildAngles__15CSchizoRotationFRC10quaternion` using actor `+0xF8` when actor `+0xF4` is nonzero; otherwise they are copied from actor `+0x108`.

The returned value of `x_atan2__Fff` replaces angle element 1. Its first argument is direction X and its second is direction Z, matching the observed `lfs f1, 0x8(r1)` and `lfs f2, 0x8(r30)` immediately before the call. The resulting three floats are passed to `SetRotations__6CActorFRC7radian3`.

`src/game/fn_8019508c.cpp` now implements this flow in C++98 and remains `NonMatching`. No target compiler comparison or test was run.
