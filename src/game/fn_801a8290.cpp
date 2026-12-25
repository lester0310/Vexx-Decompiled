// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802802B0;
extern const float lbl_802802B4;
extern const float lbl_802802B8;
extern const float lbl_802802BC;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_7TB1SB1DB12TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802802B0) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f0 = *(float*)(p + 0x108) * lbl_802802B4;
    float f1 = lbl_802802B8;
    return (f1 - f1 / (f0 + f1)) * lbl_802802BC;
}
}
