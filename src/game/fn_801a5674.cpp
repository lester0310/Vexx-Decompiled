// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FD54;
extern const float lbl_8027FD58;
extern const float lbl_8027FD5C;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1SBtT0o3C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FD54) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FD5C - *(float*)(p + 0x108) * lbl_8027FD58;
}
}
