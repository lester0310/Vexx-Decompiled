// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FDDC;
extern const float lbl_8027FDE0;
extern const float lbl_8027FDE4;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1SBtT0o02C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FDDC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FDE4 - *(float*)(p + 0x108) * lbl_8027FDE0;
}
}
