// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FC2C;
extern const float lbl_8027FC30;
extern const float lbl_8027FC34;
extern const float lbl_8027FC38;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_S4TcosBBtCT180C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FC2C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FC30 * lbl_8027FC34;
    return x_cos__Ff(x_ModAngle__Ff(f1)) * lbl_8027FC38;
}
}
