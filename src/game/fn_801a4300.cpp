// Vexx (GJXP51) - Span Area 1: fn_801a4300
// Address: 0x801A4300 - 0x801A4370 (size 0x70)
// Symbol: fn_801A4300 (fn_801A4300)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FABC;
extern const float lbl_8027FAC0;
extern const float lbl_8027FAC4;
void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A4300() {
    char stack_pad[6];
    (void)stack_pad;
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float val58 = *(float*)(p + 0x58);
    if (*(float*)(p + 0x108) < lbl_8027FABC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return val58 * lbl_8027FAC0 + *(float*)(p + 0x108) * lbl_8027FAC4;
}
}
