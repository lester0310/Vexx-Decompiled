// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280424;
extern const float lbl_80280428;
extern const float lbl_8028042C;
extern const float lbl_80280430;
extern const float lbl_80280434;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o15TsinBtT200CA1o15__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280424) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_80280428 * lbl_8028042C;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280430 + lbl_80280434;
}
}
