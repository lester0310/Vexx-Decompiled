extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FFB8;
extern const float lbl_8027FFBC;

void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A6930(void) {
    volatile char pad[16];
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float thresh = lbl_8027FFB8;
    if (*(float*)(p1 + 0x108) < thresh) {
        UpdateEffectiveTime__9CParticleFv(p1);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float t1 = *(float*)(p1 + 0x108);
    if (*(float*)(p2 + 0x108) < thresh) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    float t2 = *(float*)(p2 + 0x108);
    float prod = t1 * t2;
    return (prod + prod) * lbl_8027FFBC;
}
}
