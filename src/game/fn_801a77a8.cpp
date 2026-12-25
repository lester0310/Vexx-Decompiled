// Vexx (GJXP51)
// Address: 0x801A77A8 - 0x801A782C (size 0x84)
// Symbol: Formula_0o1ABtTtC__Fv (Formula_0o1ABtTtC__Fv)

extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float Formula_0o1ABtTtC__Fv(void) {
    float stack_pad[4];
    (void)stack_pad;
    char *firstParticle = (char *)_m_pParticle__23CParticleFormulaHandler;

    if (*(float *)(firstParticle + 0x108) < 0.0f)
        UpdateEffectiveTime__9CParticleFv(firstParticle);

    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float firstTime = *(float *)(firstParticle + 0x108);

    if (*(float *)(secondParticle + 0x108) < 0.0f) {
        UpdateEffectiveTime__9CParticleFv(secondParticle);
    }
    float secondTime = *(float *)(secondParticle + 0x108);

    return firstTime * secondTime + 0.1f;
}
}
