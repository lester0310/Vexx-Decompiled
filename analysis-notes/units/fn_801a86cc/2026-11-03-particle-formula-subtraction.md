# `fn_801A86CC` particle formula subtraction

- Retail range: `0x801A86CC`–`0x801A86E8` (`0x1C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, lines 4218–4226.
- Retail loads `_m_pParticle__23CParticleFormulaHandler` from `0x80320818`, reads the float at `particle + 0x58`, loads `lbl_80280334`, computes `constant - particleValue` with a single-precision subtraction, and returns the result.
- The DOL constant at `lbl_80280334` is `0x3F800000` (`1.0f`). The source preserves the subtraction order. This unit remains `NonMatching` pending ProDG byte comparison.
