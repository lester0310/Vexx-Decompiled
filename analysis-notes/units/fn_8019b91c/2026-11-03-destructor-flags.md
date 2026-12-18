# `fn_8019B91C` destructor flags

Retail listing `build/GJXP51/asm/auto_01_801975E8_text.s`, `0x8019B91C`–`0x8019B94C`, stores `lbl_802B54E0` in the receiver’s first word, tests argument 2 bit 0, and calls `__builtin_delete(receiver)` when set. Both `fn_8019EF18` and `fn_8019EEE0` first install their own vtable pointers, then call this helper without modifying r4; therefore they forward the same destructor flag. Updated all three function signatures and bodies to preserve that behavior. Objects remain `NonMatching`; no compilation or byte comparison was run.
