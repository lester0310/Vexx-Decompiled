# `fn_801A5610` particle linear formula

Retail listing: `build/GJXP51/asm/game/fn_801a5610.s` (`0x801A5610`–`0x801A5674`, `0x64` bytes).

The routine loads the active particle's effective time at `+0x108`. If it is below zero or unordered, it calls `UpdateEffectiveTime__9CParticleFv` and reloads the field. It returns `lbl_8027FD50 - effectiveTime * lbl_8027FD4C`; the rodata values are `1.0f` and `0.2f`. The update threshold `lbl_8027FD48` is `0.0f`.

`src/game/fn_801a5610.cpp` expresses the reload and arithmetic order from the listing. The object remains `NonMatching`; no compiler comparison was run.
