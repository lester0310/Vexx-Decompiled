// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8028023C;
extern const float lbl_80280240;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_BtT10C__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8028023C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return *(float*)(p + 0x108) * lbl_80280240;
}
}
