# `fn_801A6C6C` particle cosine formula

Retail listing: `build/GJXP51/asm/game/fn_801a6c6c.s` (`0x801A6C6C`–`0x801A6CE4`, `0x78` bytes).

It loads active particle effective time at `+0x108`. If the value is below zero or unordered, it calls `UpdateEffectiveTime__9CParticleFv` and reloads the field. It multiplies by `lbl_8028001C` (`200.0f`) and `lbl_80280020` (degrees-to-radians), wraps with `x_ModAngle__Ff`, takes `x_cos__Ff`, and scales the result by `lbl_80280024` (`0.25f`). The update threshold `lbl_80280018` is `0.0f`.

`src/game/fn_801a6c6c.cpp` now expresses the update and math operation order. It remains `NonMatching`; no compiler comparison was run.
