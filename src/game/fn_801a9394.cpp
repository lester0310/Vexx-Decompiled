// Vexx (GJXP51) - Span Area 1: fn_801a9394
// Address: 0x801A9394 - 0x801A9408 (size 0x74)
// Symbol: Formula_BtmaxSttdCDtmax__Fv (Formula_BtmaxSttdCDtmax__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802804CC;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_BtmaxSttdCDtmax__Fv() {
    char stack_pad[6];
    (void)stack_pad;
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    char* r = *(char**)(p + 0x44);
    float f31 = *(float*)(r + 0x7c);
    if (*(float*)(p + 0x108) < lbl_802804CC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    char* s = *(char**)(q + 0x44);
    float diff = f31 - *(float*)(p + 0x108);
    return (f31 - diff) / *(float*)(s + 0x7c);
}
}
