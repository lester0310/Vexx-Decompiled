extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802804C0;
void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A92C8(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float limit = *(float*)(*(char**)(p + 0x44) + 0x7c);
    volatile int dummy[2];
    if (*(float*)(p + 0x108) < lbl_802804C0) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return limit - *(float*)(p + 0x108);
}
}
