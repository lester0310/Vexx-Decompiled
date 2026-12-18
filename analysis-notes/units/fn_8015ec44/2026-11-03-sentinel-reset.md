# `fn_8015EC44` sentinel reset

- Retail range: `0x8015EC44`–`0x8015EC6C` (`0x28` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_80159BB4_text.s`, function body at `0x8015EC44`.
- The function compares its second argument with `0x0000FFFF`; if unequal it returns. If equal, it checks whether the first argument is zero; zero returns, nonzero clears the 32-bit global at `lbl_8031D088` and returns.
- Caller `fn_8015EE54` sets `r3 = 1` and `r4 = 0xFFFF` before calling it, confirming the active sentinel-reset path.
- Source is a direct C++ reconstruction with C linkage. It remains `NonMatching` pending ProDG compilation and byte comparison.
