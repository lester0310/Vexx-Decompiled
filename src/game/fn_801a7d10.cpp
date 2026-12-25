// Vexx (GJXP51) - Span Area 1: fn_801a7d10
// Address: 0x801A7D10 - 0x801A7D84 (size 0x74)
// Symbol: Formula_10TB1SB1DB10TtA1CCCS3__Fv (Formula_10TB1SB1DB10TtA1CCCS3__Fv)



extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280218;
extern const float lbl_8028021C;
extern const float lbl_80280220;
extern const float lbl_80280224;

void UpdateEffectiveTime__9CParticleFv(void *particle);

float Formula_10TB1SB1DB10TtA1CCCS3__Fv() {
    char *particle = (char *)_m_pParticle__23CParticleFormulaHandler;
    float effectiveTime = *(float *)(particle + 0x108);

    if (effectiveTime < lbl_80280218) {
        UpdateEffectiveTime__9CParticleFv(particle);
    }
    float currentTime = *(float *)(particle + 0x108);

    float firstProduct = currentTime * lbl_8028021C + lbl_80280220;
    float numerator = lbl_80280220;
    float ratio = numerator / firstProduct;
    float difference = numerator - ratio;
    return difference * lbl_8028021C - lbl_80280224;
}
}
