// Vexx (GJXP51) - Span Area 1: fn_801a86cc
// Address: 0x801A86CC - 0x801A86E8 (size 0x1C)
// Symbol: fn_801A86CC (fn_801A86CC)



extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280334;

float fn_801A86CC() {
    char* particle = (char*)_m_pParticle__23CParticleFormulaHandler;
    float constantValue = lbl_80280334;
    float particleValue = *(float*)(particle + 0x58);
    return constantValue - particleValue;
}
}
