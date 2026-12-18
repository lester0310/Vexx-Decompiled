# `fn_801AA380` particle formula

- Retail range: `0x801AA380`–`0x801AA3A8` (`0x28` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, lines 6413–6424.
- Retail reads the particle handler pointer from `_m_pParticle__23CParticleFormulaHandler` (`0x80320818`), loads the float at object offset `+0x58`, computes `lbl_80280694 - value`, multiplies by `lbl_80280698`, and returns the result.
- The DOL constants are `lbl_80280694 = 1.0f` and `lbl_80280698 = 0.5f`. Source keeps the original single-precision operation order. The unit remains `NonMatching` pending ProDG comparison.
