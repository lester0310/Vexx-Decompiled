# `fn_80164128` base update forwarder

Retail range: `0x80164128`–`0x80164148` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_80159BB4_text.s` saves the link register, calls `Update__6CActorFf` without modifying the receiver in `r3` or delta in `f1`, then restores the link register and returns. `fn_80164128` is also present in a function-pointer table in `build/GJXP51/asm/auto_04_802A678C_data.s`. Existing source `src/game/fn_8015eeb8.cpp` uses the matching signature `void Update__6CActorFf(void *actor, float delta)` for the same base routine.

The recovered implementation in `src/game/fn_80164128.cpp` forwards those values unchanged. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
