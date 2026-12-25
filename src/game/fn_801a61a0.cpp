// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FEAC;
extern const float lbl_8027FEB0;
extern const float lbl_8027FEB4;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_0o5SBtD5C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FEAC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FEB4 - *(float*)(p + 0x108) * lbl_8027FEB0;
}
}
