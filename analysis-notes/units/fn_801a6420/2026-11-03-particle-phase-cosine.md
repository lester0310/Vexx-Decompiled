# `fn_801A6420` particle phase cosine

Retail listing: `build/GJXP51/asm/game/fn_801a6420.s` (`0x801A6420`–`0x801A64A4`, `0x84` bytes).

The function saves the current particle pointer and checks its effective time at `+0x108` against zero. Below-zero or unordered time calls `UpdateEffectiveTime__9CParticleFv` with that pointer and reloads the time from the saved particle. It then reloads the global current-particle pointer and doubles that particle's float at `+0x58`. The phase is `effectiveTime * 1700.0f + doubledValue`, multiplied by degrees-to-radians, wrapped by `x_ModAngle__Ff`, passed to `x_cos__Ff`, and scaled by `3.0f`.

The source deliberately keeps the saved time particle separate from the post-update global phase particle, following the retail register/data flow. It remains `NonMatching`; no compiler comparison was run.
