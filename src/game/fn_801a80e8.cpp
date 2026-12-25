// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280280;
extern const float lbl_80280284;
extern const float lbl_80280288;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_8TB1SB1DB2TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280280) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float t = *(float*)(p + 0x108);
    float f1 = lbl_80280284;
    return (f1 - f1 / (t + t + f1)) * lbl_80280288;
}
}
