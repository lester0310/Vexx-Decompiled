// Vexx (GJXP51) - Span Area 1: fn_801aa380
// Address: 0x801AA380 - 0x801AA3A8 (size 0x28)
// Symbol: fn_801AA380 (fn_801AA380)



extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280694;
extern const float lbl_80280698;

float fn_801AA380() {
    char* particle = (char*)_m_pParticle__23CParticleFormulaHandler;
    float remaining = lbl_80280694 - *(float*)(particle + 0x58);
    return remaining * lbl_80280698;
}
}
