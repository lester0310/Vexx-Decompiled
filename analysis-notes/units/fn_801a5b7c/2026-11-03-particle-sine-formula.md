# `fn_801A5B7C` particle sine formula

Retail listing: `build/GJXP51/asm/game/fn_801a5b7c.s` (`0x801A5B7C`–`0x801A5BE8`, `0x6C` bytes).

The function reads the current particle at `_m_pParticle__23CParticleFormulaHandler` and checks its effective time at `+0x108` against `lbl_8027FDF0` (`0.0f`). If the value is less than zero or unordered, it calls `UpdateEffectiveTime__9CParticleFv` and reloads the field. It then multiplies the effective time by `lbl_8027FDF4` (`150.0f`) and `lbl_8027FDF8` (degrees-to-radians factor), passes the result through `x_ModAngle__Ff`, and returns `x_sin__Ff` of that angle.

`src/game/fn_801a5b7c.cpp` expresses the update, reload, multiply sequence, and nested math calls. The object remains `NonMatching`; no compiler comparison was run.
