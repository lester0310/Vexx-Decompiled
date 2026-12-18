# `fn_8015C384` conditional global clear

Retail range: `0x8015C384`–`0x8015C3AC` (`0x28` bytes).

The listing in `build/GJXP51/asm/auto_01_80159BB4_text.s` compares `r4` to `0xFFFFFFFF`; if unequal, it returns. It then checks `r3` for zero and returns if zero. Only when both conditions pass does it store zero to `lbl_8031D070`. The symbol map identifies this label as an 8-byte BSS object; the routine writes its first word. A nearby caller, `fn_8015C54C`, passes `(1, 0xFFFFFFFF)`, confirming the argument positions and exercised path.

The C++ recovery in `src/game/fn_8015c384.cpp` preserves those exact tests and the 32-bit global store. The unit remains `NonMatching`; no byte match was attempted. `git diff --check` passed. No full build was run.
