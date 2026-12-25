extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802804A4;
extern const float lbl_802804A8;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_eirTtT900__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float limit = *(float*)(p + 0x58);
    if (*(float*)(p + 0x108) < lbl_802804A4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return limit * *(float*)(p + 0x108) * lbl_802804A8;
}
}
