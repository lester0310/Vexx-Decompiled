// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280268;
extern const float lbl_8028026C;
extern const float lbl_80280270;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_10TB1SB1DB2TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280268) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float t = *(float*)(p + 0x108);
    float f1 = lbl_8028026C;
    return (f1 - f1 / (t + t + f1)) * lbl_80280270;
}
}
