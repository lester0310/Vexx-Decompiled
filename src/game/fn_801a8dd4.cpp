// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280410;
extern const float lbl_80280414;
extern const float lbl_80280418;
extern const float lbl_8028041C;
extern const float lbl_80280420;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o1TsinBtT100CA1o15__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280410) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_80280414 * lbl_80280418;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8028041C + lbl_80280420;
}
}
