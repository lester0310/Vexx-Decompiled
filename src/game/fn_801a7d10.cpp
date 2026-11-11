// Vexx (GJXP51) - Span Area 1: fn_801a7d10
// Address: 0x801A7D10 - 0x801A7D84 (size 0x74)
// Symbol: fn_801A7D10 (fn_801A7D10)



extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280218;
extern const float lbl_8028021C;
extern const float lbl_80280220;
extern const float lbl_80280224;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float fn_801A7D10() {
    char *particle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float effectiveTime = *(float *)(particle + 0x108);

    if (!(effectiveTime >= lbl_80280218)) {
        UpdateEffectiveTime__9CParticleFv(particle);
        effectiveTime = *(float *)(particle + 0x108);
    }

    float numerator = lbl_80280220;
    float firstProduct = effectiveTime * lbl_8028021C + numerator;
    float ratio = numerator / firstProduct;
    float difference = numerator - ratio;
    return difference * lbl_8028021C - lbl_80280224;
}
}
