# `fn_801A72E0` particle cosine formula

Retail listing: `build/GJXP51/asm/game/fn_801a72e0.s` (`0x801A72E0`–`0x801A7358`, `0x78` bytes).

The function reads active particle effective time at `+0x108`; below-zero or unordered time triggers `UpdateEffectiveTime__9CParticleFv` followed by a reload. It computes `x_cos__Ff(x_ModAngle__Ff(effectiveTime * 175.0f * degreesToRadians)) * 0.066667f`. Retail constants are `lbl_802800F4 = 0`, `lbl_802800F8 = 175`, `lbl_802800FC = 0.017453292`, and `lbl_80280100 = 0.066667`.

`src/game/fn_801a72e0.cpp` preserves the refresh check and instruction-level operation order. It remains `NonMatching`; no compiler comparison was run.
