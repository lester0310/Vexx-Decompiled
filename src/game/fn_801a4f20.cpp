// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FC3C;
extern const float lbl_8027FC40;
extern const float lbl_8027FC44;
extern const float lbl_8027FC48;
extern const float lbl_8027FC4C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_10TsinBBtA0o5CT360C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FC3C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = (*(float*)(p + 0x108) + lbl_8027FC40) * lbl_8027FC44 * lbl_8027FC48;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FC4C;
}
}
