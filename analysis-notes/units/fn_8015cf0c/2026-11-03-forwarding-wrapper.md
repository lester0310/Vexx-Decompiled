# `fn_8015CF0C` forwarding wrapper

Retail range: `0x8015CF0C`–`0x8015CF2C` (`0x20` bytes).

The listing in `build/GJXP51/asm/auto_01_8015CB8C_text.s` saves the link register, calls `fn_8015CB8C` without changing `r3`, restores the link register, and returns. The matching function pointer table entry in `build/GJXP51/asm/auto_04_802A678C_data.s` supports the callback/method form. The callee listing in `build/GJXP51/asm/auto_01_8015AE28_text.s` saves `r3` as its receiver and reads fields from that object. The source wrapper therefore forwards `void *self` to `fn_8015CB8C`.

The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
