# `fn_801A601C` particle scaled time

Retail listing: `build/GJXP51/asm/game/fn_801a601c.s` (`0x801A601C`–`0x801A6074`, `0x58` bytes).

It checks active particle effective time at `+0x108` against zero. A below-zero or unordered value triggers `UpdateEffectiveTime__9CParticleFv(particle)` and a reload. It returns the effective time multiplied by `lbl_8027FE84` (`8.0f`); `lbl_8027FE80` is zero.

`src/game/fn_801a601c.cpp` now expresses the update path and scale. The unit remains `NonMatching`; no compiler comparison was run.
