// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280118;
extern const float lbl_8028011C;
extern const float lbl_80280120;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_B5StCD5__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280118) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return (lbl_8028011C - *(float*)(p + 0x108)) * lbl_80280120;
}
}
