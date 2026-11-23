extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280520;
extern const float lbl_80280524;

void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A96E8(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float limit = *(float*)(*(char**)(p + 0x44) + 0x7c);
    volatile int dummy[2];
    if (*(float*)(p + 0x108) < lbl_80280520) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float denom = *(float*)(*(char**)(p2 + 0x44) + 0x7c);
    return lbl_80280524 - ((limit - *(float*)(p + 0x108)) / denom);
}
}
