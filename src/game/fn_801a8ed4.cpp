// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280438;
extern const float lbl_8028043C;
extern const float lbl_80280440;
extern const float lbl_80280444;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_5TB1SB1DB4TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280438) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f0 = *(float*)(p + 0x108) * lbl_8028043C;
    float f1 = lbl_80280440;
    return (f1 - f1 / (f0 + f1)) * lbl_80280444;
}
}
