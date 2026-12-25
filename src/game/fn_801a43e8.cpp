// Vexx (GJXP51) - Span Area 1: fn_801a43e8
// Address: 0x801A43E8 - 0x801A440C (size 0x24)
// Symbol: Formula_90A400Teir__Fv (Formula_90A400Teir__Fv)



extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FAD8;
extern const float lbl_8027FADC;

float Formula_90A400Teir__Fv() {
    char *particle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float value = *(float *)(particle + 0x58);
    return value * lbl_8027FAD8 + lbl_8027FADC;
}
}
