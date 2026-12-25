extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F9A4;
extern const float lbl_8027F9A8;
extern const float lbl_8027F9AC;
extern const float lbl_8027F9B0;
extern const float lbl_8027F9B4;

void UpdateEffectiveTime__9CParticleFv(void *particle);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_BtT6CTsinB120TtAeirT360C__Fv(void) {
    float stack_pad[4];
    (void)stack_pad;

    char *p1 = (char *)_m_pParticle__23CParticleFormulaHandler;
    if (*(float *)(p1 + 0x108) < lbl_8027F9A4)
        UpdateEffectiveTime__9CParticleFv(p1);

    char *p2 = (char *)_m_pParticle__23CParticleFormulaHandler;
    float f30 = *(float *)(p1 + 0x108);

    if (*(float *)(p2 + 0x108) < lbl_8027F9A4) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }

    char *h = (char *)_m_pParticle__23CParticleFormulaHandler;
    float val = *(float *)(p2 + 0x108) * lbl_8027F9A8 + *(float *)(h + 0x58) * lbl_8027F9AC;
    return f30 * lbl_8027F9B4 * x_sin__Ff(x_ModAngle__Ff(val * lbl_8027F9B0));
}
}
