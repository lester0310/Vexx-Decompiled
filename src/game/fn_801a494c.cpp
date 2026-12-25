// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FB8C;
extern const float lbl_8027FB90;
extern const float lbl_8027FB94;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_tT2200TeirT360__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FB8C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    return *(float*)(p + 0x108) * lbl_8027FB90 * *(float*)(q + 0x58)
        * lbl_8027FB94;
}
}
