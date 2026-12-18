# `fn_8015D624` mode-change reset

- Retail range: `0x8015D624`–`0x8015D644` (`0x20` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_80159BB4_text.s`, lines 4258–4267.
- The function compares the integer at object offset `+0x50` with its second argument. If equal, it returns without stores. Otherwise it stores the argument at `+0x50`, loads the float constant at `lbl_802755D4` (`0.0f` in the retail DOL), stores that value at `+0x54`, and returns.
- Callers `fn_8015D4F4`, `fn_8015D568`, and `fn_8015D5C4` pass mode values 0–3, supporting the mode/state interpretation.
- The source is a direct C++ reconstruction and remains `NonMatching`; a ProDG object comparison has not been run.
