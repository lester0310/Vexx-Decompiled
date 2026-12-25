extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280058;
extern const float lbl_8028005C;
extern const float lbl_80280060;
extern const float lbl_80280064;
extern const float lbl_80280068;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1o25TB1SB1DB25TtA1CCCS2o5__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280058) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = lbl_80280060;
    float f0 = *(float*)(p + 0x108) * lbl_8028005C + f1;
    return (f1 - f1 / f0) * lbl_80280064 - lbl_80280068;
}
}
