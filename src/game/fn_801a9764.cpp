// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280528;
extern const float lbl_8028052C;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_ttdDtmaxS0o3__Fv() {
    char stack_pad[6];
    (void)stack_pad;
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    char* r = *(char**)(p + 0x44);
    float f31 = *(float*)(r + 0x7c);
    if (*(float*)(p + 0x108) < lbl_80280528) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    char* s = *(char**)(q + 0x44);
    return (f31 - *(float*)(p + 0x108)) / *(float*)(s + 0x7c) - lbl_8028052C;
}
}
