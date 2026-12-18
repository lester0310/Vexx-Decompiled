# `fn_801A44B8` particle scaled time

Retail listing: `build/GJXP51/asm/game/fn_801a44b8.s` (`0x801A44B8`–`0x801A4510`, `0x58` bytes).

The function reads the active particle's effective time at `+0x108`. When it is below zero or unordered, it calls `UpdateEffectiveTime__9CParticleFv` with the particle pointer as the implicit receiver and reloads the field. It returns that time multiplied by `lbl_8027FB08` (`-2.75f`); the refresh threshold `lbl_8027FB04` is zero.

`src/game/fn_801a44b8.cpp` now expresses the refresh and signed scale. It remains `NonMatching`; no compiler comparison was run.
