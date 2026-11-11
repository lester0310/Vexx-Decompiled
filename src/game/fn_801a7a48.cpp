// Vexx (GJXP51) - Span Area 1: fn_801a7a48
// Address: 0x801A7A48 - 0x801A7AD4 (size 0x8C)
// Symbol: fn_801A7A48 (fn_801A7A48)



extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802801D4;
extern const float lbl_802801D8;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float fn_801A7A48(void) {
    char *firstParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float firstTime = *(float *)(firstParticle + 0x108);

    if (!(firstTime >= lbl_802801D4))
        UpdateEffectiveTime__9CParticleFv(firstParticle);

    char *secondParticle = (char *)_m_pParticle__23CParticleFormulaHandler;
    firstTime = *(float *)(firstParticle + 0x108);
    float secondTime = *(float *)(secondParticle + 0x108);

    if (!(secondTime >= lbl_802801D4)) {
        UpdateEffectiveTime__9CParticleFv(secondParticle);
        secondTime = *(float *)(secondParticle + 0x108);
    }

    float product = firstTime * secondTime;
    float doubledProduct = product + product;
    return lbl_802801D8 - doubledProduct;
}
}
