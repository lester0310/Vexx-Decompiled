# `fn_801A86AC` particle formula expression

The retail function reads `_m_pParticle__23CParticleFormulaHandler`, loads `lbl_80280330`, reads a float from the particle object at `+0x58`, then executes `fsubs f1, f0, f1` followed by `fadds f1, f1, f0`. The source now expresses that instruction order as `(constantValue - particleValue) + constantValue`.

The adjacent recovered `fn_801A86CC` uses the same singleton and `+0x58` field, supporting the shared object layout. This object remains `NonMatching`; no compiler comparison or dashboard update was performed.
