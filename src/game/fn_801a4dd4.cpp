// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FC14;
extern const float lbl_8027FC18;
extern const float lbl_8027FC1C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_BsinBtT250CCT2__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FC14) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float s = x_sin__Ff(x_ModAngle__Ff(*(float*)(p + 0x108) * lbl_8027FC18 * lbl_8027FC1C));
    return s + s;
}
}
