// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FCAC;
extern const float lbl_8027FCB0;
extern const float lbl_8027FCB4;
extern const float lbl_8027FCB8;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_20TsinBBtT2CT180C(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FCAC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * 2.0f * lbl_8027FCB0 * lbl_8027FCB4;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FCB8;
}
}
