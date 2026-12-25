// Vexx (GJXP51) - Span Area 1: fn_801a8544
// Address: 0x801A8544 - 0x801A85C0 (size 0x7C)
// Symbol: Formula_tTt__Fv (Formula_tTt__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_tTt__Fv() {
    char pad[16];
    void** pp = &_m_pParticle__23CParticleFormulaHandler;
    void* p1 = *pp;
    if (*(float*)((char*)p1 + 0x108) < 0.0f) {
        UpdateEffectiveTime__9CParticleFv(p1);
    }
    void* p2 = *pp;
    float f1 = *(float*)((char*)p1 + 0x108);
    if (*(float*)((char*)p2 + 0x108) < 0.0f) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    return f1 * *(float*)((char*)p2 + 0x108);
}
}
