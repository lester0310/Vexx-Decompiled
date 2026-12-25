// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FAA8;
extern const float lbl_8027FAAC;
extern const float lbl_8027FAB0;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_eirT200ABtT300C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FAA8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FAB0 - *(float*)(p + 0x108) * lbl_8027FAAC;
}
}
