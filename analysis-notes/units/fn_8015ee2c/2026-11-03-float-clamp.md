# `fn_8015EE2C` float clamp

- Retail range: `0x8015EE2C`–`0x8015EE54` (`0x28` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_80159BB4_text.s`, lines 5929–5941.
- Arguments are the object pointer in `r3` and float input in `f1`. Retail compares the input against `lbl_8027589C` (`0.0f`). For a negative input it stores `lbl_802758A0` at object offset `+0x78`; otherwise it stores the input at `+0x78`.
- The first word at `lbl_802758A0` is `0x7149F2CA`, the IEEE-754 representation of `1.0e30f`. The DOL confirms `lbl_8027589C` is `0x00000000` (`0.0f`).
- Caller `fn_8015A730` passes the object from offset `+0x294` and the float at `lbl_8027517C`.
- Source is semantic C++ recovery and remains `NonMatching`; no ProDG object comparison was performed.
