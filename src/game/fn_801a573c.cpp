// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FD6C;
extern const float lbl_8027FD70;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1St__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FD6C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FD70 - *(float*)(p + 0x108);
}
}
