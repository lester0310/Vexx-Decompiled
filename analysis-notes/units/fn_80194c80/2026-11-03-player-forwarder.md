# `fn_80194C80` player forwarder

Retail range: `0x80194C80`–`0x80194CA0` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_80193F24_text.s` saves the link register and calls `fn_80197A34` without altering `r3`, then restores the link register and returns. The callee listing in `build/GJXP51/asm/auto_01_801975E8_text.s` immediately saves `r3` as the player receiver and reads fields from that object. Existing source callers also pass a `void *player` to `fn_80197A34`. The implementation in `src/game/fn_80194c80.cpp` forwards the player pointer.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
