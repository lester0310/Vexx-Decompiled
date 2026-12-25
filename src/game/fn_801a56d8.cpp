// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FD60;
extern const float lbl_8027FD64;
extern const float lbl_8027FD68;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_0o5SBtT0o02C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FD60) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FD68 - *(float*)(p + 0x108) * lbl_8027FD64;
}
}
