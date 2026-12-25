// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802803DC;
extern const float lbl_802803E0;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1o75St__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802803DC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_802803E0 - *(float*)(p + 0x108);
}
}
