// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FBB8;
extern const float lbl_8027FBBC;
extern const float lbl_8027FBC0;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT120CT2__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FBB8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float s = x_sin__Ff(x_ModAngle__Ff(*(float*)(p + 0x108) * lbl_8027FBBC * lbl_8027FBC0));
    return s + s;
}
}
