// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FD48;
extern const float lbl_8027FD4C;
extern const float lbl_8027FD50;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1SBtT0o2C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FD48) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FD50 - *(float*)(p + 0x108) * lbl_8027FD4C;
}
}
