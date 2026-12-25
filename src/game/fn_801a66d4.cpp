// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FF54;
extern const float lbl_8027FF58;
extern const float lbl_8027FF5C;
extern const float lbl_8027FF60;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_2o5TB1SB1DB12TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FF54) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f0 = *(float*)(p + 0x108) * lbl_8027FF58;
    float f1 = lbl_8027FF5C;
    return (f1 - f1 / (f0 + f1)) * lbl_8027FF60;
}
}
