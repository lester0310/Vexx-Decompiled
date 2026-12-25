// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FAFC;
extern const float lbl_8027FB00;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_BsinBtT250CCT2__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FAFC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return *(float*)(p + 0x108) * lbl_8027FB00;
}
}
