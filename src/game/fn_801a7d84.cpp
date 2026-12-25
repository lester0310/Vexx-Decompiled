// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280228;
extern const float lbl_8028022C;
extern const float lbl_80280230;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_B0o5StCD4__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280228) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return (lbl_8028022C - *(float*)(p + 0x108)) * lbl_80280230;
}
}
