// Vexx (GJXP51) - Span Area 1: fn_801a7a48
// Address: 0x801A7A48 - 0x801A7AD4 (size 0x8C)
// Symbol: fn_801A7A48 (fn_801A7A48)

extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float fn_801A7A48(void) {
    float stack_pad[4];
    (void)stack_pad;

    char *p = (char *)_m_pParticle__23CParticleFormulaHandler;
    if (*(float *)(p + 0x108) < 0.0f)
        UpdateEffectiveTime__9CParticleFv(p);

    char *p2 = (char *)_m_pParticle__23CParticleFormulaHandler;
    float t1 = *(float *)(p + 0x108);
    if (*(float *)(p2 + 0x108) < 0.0f)
        UpdateEffectiveTime__9CParticleFv(p2);

    float t2 = *(float *)(p2 + 0x108);
    float product = t1 * t2;
    return 1.75f - (product + product);
}
}
