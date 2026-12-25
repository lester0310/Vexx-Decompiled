extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FCDC;
extern const float lbl_8027FCE0;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_sinB200TtC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float limit = *(float*)(*(char**)(p + 0x44) + 0x7c);
    if (*(float*)(p + 0x108) < lbl_8027FCDC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return (limit - *(float*)(p + 0x108)) - lbl_8027FCE0;
}
}
