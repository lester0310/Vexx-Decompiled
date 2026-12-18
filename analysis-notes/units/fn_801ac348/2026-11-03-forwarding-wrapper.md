# `fn_801AC348` forwarding wrapper

Retail range: `0x801AC348`–`0x801AC368` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_801A7BDC_text.s` saves the link register, calls `fn_800CBFD4` without changing `r3`, restores the link register and returns. The corresponding entry in `build/GJXP51/asm/auto_04_802A678C_data.s` places `fn_801AC348` in a function-pointer table, consistent with the incoming object pointer being forwarded in `r3` as the method receiver. The source wrapper therefore accepts `void *self` and passes it to `fn_800CBFD4`.

The callee is a recovered symbol stub in `src/game/actor_hierarchy_behavior_suite.cpp`; its C-linkage definition currently has an empty parameter list, but this wrapper call relies on the PowerPC ABI receiver in `r3`. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
