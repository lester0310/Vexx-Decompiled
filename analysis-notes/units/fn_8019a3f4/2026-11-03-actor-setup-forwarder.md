# `fn_8019A3F4` actor setup forwarder

Retail range: `0x8019A3F4`–`0x8019A414` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` saves the link register, calls `fn_800BCCFC` without changing `r3`, then restores the link register and returns. Its function-pointer table entry is in `build/GJXP51/asm/auto_04_802A678C_data.s`. The callee listing in `build/GJXP51/asm/auto_01_800B9FA0_text.s` saves `r3` as its actor receiver and checks the actor flag at offset `0x44`. The source wrapper therefore forwards the actor pointer.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
