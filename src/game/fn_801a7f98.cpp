// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8028025C;
extern const float lbl_80280260;
extern const float lbl_80280264;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_7TB1SB1DB2TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8028025C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float t = *(float*)(p + 0x108);
    float f1 = lbl_80280260;
    return (f1 - f1 / (t + t + f1)) * lbl_80280264;
}
}
