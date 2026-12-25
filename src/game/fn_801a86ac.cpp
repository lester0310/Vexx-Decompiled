// Vexx (GJXP51) - Span Area 1: fn_801a86ac
// Address: 0x801A86AC - 0x801A86CC (size 0x20)
// Symbol: Formula_B1SeirCA1__Fv (Formula_B1SeirCA1__Fv)



extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280330;

float Formula_B1SeirCA1__Fv() {
    char *particle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float constantValue = lbl_80280330;
    float particleValue = *(float *)(particle + 0x58);
    return (constantValue - particleValue) + constantValue;
}
}
