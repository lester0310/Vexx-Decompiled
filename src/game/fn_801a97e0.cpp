// Vexx (GJXP51) - Span Area 1: fn_801a97e0
// Address: 0x801A97E0 - 0x801A9850 (size 0x70)
// Symbol: Formula_ttdDtmax__Fv (Formula_ttdDtmax__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280530;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_ttdDtmax__Fv() {
    char stack_pad[6];
    (void)stack_pad;
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    char* r = *(char**)(p + 0x44);
    float f31 = *(float*)(r + 0x7c);
    if (*(float*)(p + 0x108) < lbl_80280530) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    char* s = *(char**)(q + 0x44);
    return (f31 - *(float*)(p + 0x108)) / *(float*)(s + 0x7c);
}
}
