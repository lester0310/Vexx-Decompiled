// Vexx (GJXP51) - Span Area 1: fn_801a8158
// Address: 0x801A8158 - 0x801A81C4 (size 0x6C)
// Symbol: fn_801A8158 (fn_801A8158)



extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8028028C;
extern const float lbl_80280290;
extern const float lbl_80280294;
void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A8158(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8028028C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float t = *(float*)(p + 0x108);
    return (lbl_80280290 - lbl_80280290 / (t + lbl_80280290)) * lbl_80280294;
}
}
