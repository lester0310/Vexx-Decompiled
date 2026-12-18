# `fn_801A7A48` two-particle product formula

Retail listing: `build/GJXP51/asm/game/fn_801a7a48.s` (`0x801A7A48`–`0x801A7AD4`, `0x8C` bytes). The threshold `lbl_802801D4` is `0.0f`; `lbl_802801D8` is `1.75f`.

The routine loads the current particle and updates its effective time at `+0x108` when below zero or unordered. It then reloads the global current-particle pointer, reads the first particle's effective time, and separately checks/updates the current particle's effective time. The result is `1.75f - (firstTime * currentTime + firstTime * currentTime)`.

The retail call sites pass each particle pointer in `r3` to `UpdateEffectiveTime__9CParticleFv` as the implicit `this` argument. This ABI correction is applied to the recovered call sites in `fn_801A5B7C`, `fn_801A5610`, `fn_801A6C6C`, `fn_801A72E0`, and `fn_801A7D10` as well as this function.

`src/game/fn_801a7a48.cpp` preserves the originally saved particle pointer separately from the reloaded current pointer. All involved units remain `NonMatching`; no compiler comparison was run.
