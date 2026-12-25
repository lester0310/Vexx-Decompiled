// Vexx (GJXP51) - Span Area 1: fn_801a5260
// Address: 0x801A5260 - 0x801A527C (size 0x1C)
// Symbol: fn_801A5260 (fn_801A5260)



extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FCC0;

float fn_801A5260() {
    char* particle = (char*)_m_pParticle__23CParticleFormulaHandler;
    return lbl_8027FCC0 - *(float*)(particle + 0x58);
}
}
