# `fn_8015D644` sentinel wrapper

- Retail range: `0x8015D644`–`0x8015D670` (`0x2C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_80159BB4_text.s`, lines 4270–4283.
- The wrapper calls `fn_8015D49C` with `r3 = 1` and `r4 = 0x0000FFFF` and returns. The source now expresses this call directly.
- The callee at `0x8015D49C` clears global `lbl_8031D080` when the selector equals `0xFFFF` and the active argument is nonzero. That callee behavior is documented here only as context; this change leaves its source untouched.
- The wrapper remains `NonMatching`; its ProDG output has not been compared with the retail body.
