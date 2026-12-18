# `fn_801A7B84` particle scaled time

Retail listing: `build/GJXP51/asm/game/fn_801a7b84.s` (`0x801A7B84`–`0x801A7BDC`, `0x58` bytes).

The function loads active particle effective time at `+0x108`. It updates and reloads that field when it is below zero or unordered, passing the particle pointer as `UpdateEffectiveTime__9CParticleFv`'s implicit receiver. It returns the effective time multiplied by `lbl_802801F0` (`7.0f`); `lbl_802801EC` is the zero threshold.

`src/game/fn_801a7b84.cpp` now expresses the flow. It remains `NonMatching`; no compiler comparison was run.
