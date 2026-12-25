// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8028050C;
extern const float lbl_80280510;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1o5Tttd__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float limit = *(float*)(*(char**)(p + 0x44) + 0x7c);
    if (*(float*)(p + 0x108) < lbl_8028050C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return (limit - *(float*)(p + 0x108)) * lbl_80280510;
}
}
