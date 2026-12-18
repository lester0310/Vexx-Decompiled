# `fn_801A5260` particle formula value

- Retail range: `0x801A5260`–`0x801A527C` (`0x1C` bytes).
- Primary evidence: `build/GJXP51/asm/auto_01_801A4FBC_text.s`, instructions at `0x801A5260`–`0x801A5278`.
- Retail loads `_m_pParticle__23CParticleFormulaHandler` from `0x80320818`, loads the float at that object pointer plus `0x58`, loads `lbl_8027FCC0`, subtracts the object float from the constant, and returns the result in `f1`.
- The DOL stores `0x3F800000` (`1.0f`) at `lbl_8027FCC0`. Source expresses the global pointer read and subtraction in C++; the unit remains `NonMatching` pending ProDG comparison.
