// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280504;
extern const float lbl_80280508;

void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A9588(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float limit = *(float*)(*(char**)(p + 0x44) + 0x7c);
    volatile int dummy[2];
    if (*(float*)(p + 0x108) < lbl_80280504) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return (limit - *(float*)(p + 0x108)) * lbl_80280508;
}
}
