// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FE14;
void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A5CC4() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FE14) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float t = *(float*)(p + 0x108);
    return t + t;
}
}
