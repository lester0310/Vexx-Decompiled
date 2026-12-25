// Vexx (GJXP51)
// Address: 0x801A87BC - 0x801A8844 (size 0x88)
// Symbol: Formula_tTtT10__Fv (Formula_tTtT10__Fv)

extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float Formula_tTtT10__Fv(void) {
    float stack_pad[4];
    (void)stack_pad;
    char *firstParticle = (char *)_m_pParticle__23CParticleFormulaHandler;

    if (*(float *)(firstParticle + 0x108) < 0.0f)
        UpdateEffectiveTime__9CParticleFv(firstParticle);

    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float firstTime = *(float *)(firstParticle + 0x108);
    if (*(float *)(secondParticle + 0x108) < 0.0f)
        UpdateEffectiveTime__9CParticleFv(secondParticle);

    return firstTime * *(float *)(secondParticle + 0x108) * 10.0f;
}
}
