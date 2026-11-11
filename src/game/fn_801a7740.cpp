// Vexx (GJXP51) - Span Area 1: fn_801a7740
// Address: 0x801A7740 - 0x801A77A8 (size 0x68)
// Symbol: fn_801A7740 (fn_801A7740)



extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern float lbl_80280188;
extern float lbl_8028018C;
extern float lbl_80280190;
void UpdateEffectiveTime__9CParticleFv(void* self);

float fn_801A7740() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280188) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float speed = *(float*)(p + 0x108) * lbl_8028018C;
    return lbl_80280190 - lbl_80280190 / (speed + lbl_80280190);
}
}
