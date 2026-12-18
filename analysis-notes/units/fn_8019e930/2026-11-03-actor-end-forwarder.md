# `fn_8019E930` actor end forwarder

Retail range: `0x8019E930`–`0x8019E950` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_801975E8_text.s` saves the link register, calls `fn_8019B77C` without changing `r3`, and returns. The callee listing at `0x8019B77C` saves `r3` as its receiver, optionally invokes a callback referenced by `self + 0x26C`, and calls `CActor::End`. The implementation in `src/game/fn_8019e930.cpp` forwards the receiver unchanged.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
