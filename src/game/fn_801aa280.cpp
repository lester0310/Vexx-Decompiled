// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280680;
extern const float lbl_80280684;

void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801AA280(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280680) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return *(float*)(p + 0x108) * lbl_80280684;
}
}
