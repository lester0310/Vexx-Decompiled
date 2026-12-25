// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FFC0;
extern const float lbl_8027FFC4;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_tT15__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FFC0) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return *(float*)(p + 0x108) * lbl_8027FFC4;
}
}
