// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FB2C;
extern const float lbl_8027FB30;
extern const float lbl_8027FB34;
extern const float lbl_8027FB38;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_10TsinBBtA0o5CT360C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FB2C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FB30 * lbl_8027FB34;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FB38 + lbl_8027FB38;
}
}