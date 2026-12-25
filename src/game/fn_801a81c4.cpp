// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280298;
extern const float lbl_8028029C;
extern const float lbl_802802A0;
extern const float lbl_802802A4;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_21TB1SB1DB12TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280298) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f0 = *(float*)(p + 0x108) * lbl_8028029C;
    float f1 = lbl_802802A0;
    return (f1 - f1 / (f0 + f1)) * lbl_802802A4;
}
}
