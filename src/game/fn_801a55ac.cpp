// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FD3C;
extern const float lbl_8027FD40;
extern const float lbl_8027FD44;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1SBtT0o4C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FD3C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FD44 - *(float*)(p + 0x108) * lbl_8027FD40;
}
}
