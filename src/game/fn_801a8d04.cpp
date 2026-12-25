// Vexx (GJXP51) - Span Area 1: fn_801a8d04
// Address: 0x801A8D04 - 0x801A8D70 (size 0x6C)
// Symbol: Formula_1DBtT8A0o01C__Fv (Formula_1DBtT8A0o01C__Fv)



extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802803F4;
extern const float lbl_802803F8;
extern const float lbl_802803FC;
extern const float lbl_80280400;
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1DBtT8A0o01C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802803F4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float t = *(float*)(p + 0x108);
    return lbl_80280400 / (t * lbl_802803F8 + lbl_802803FC);
}
}
