// Vexx (GJXP51) - Span Area 1: fn_801a9850
// Address: 0x801A9850 - 0x801A98C4 (size 0x74)
// Symbol: Formula_BtL0o6C__Fv (Formula_BtL0o6C__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280534;
extern const float lbl_80280538;
extern const float lbl_8028053C;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_BtL0o6C__Fv() {
    char stack_pad[6];
    (void)stack_pad;
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f31 = lbl_80280534;
    if (*(float*)(p + 0x108) < f31) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return (*(float*)(p + 0x108) < lbl_80280538) ? lbl_8028053C : f31;
}
}
