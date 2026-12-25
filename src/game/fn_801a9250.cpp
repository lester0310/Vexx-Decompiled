extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802804B4;
extern const float lbl_802804B8;
extern const float lbl_802804BC;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_0o5TB1SttdC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float limit = *(float*)(*(char**)(p + 0x44) + 0x7c);
    if (*(float*)(p + 0x108) < lbl_802804B4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return (lbl_802804B8 - (limit - *(float*)(p + 0x108))) * lbl_802804BC;
}
}
