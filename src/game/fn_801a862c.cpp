// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8028031C;
extern const float lbl_80280320;
extern const float lbl_80280324;
extern const float lbl_80280328;
extern const float lbl_8028032C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_20TsinBtT180CA1__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8028031C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_80280320 * lbl_80280324;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280328 + lbl_8028032C;
}
}
