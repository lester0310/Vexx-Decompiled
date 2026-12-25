// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FDAC;
extern const float lbl_8027FDB0;
extern const float lbl_8027FDB4;
extern const float lbl_8027FDB8;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT120CT0o8__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FDAC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FDB0 * lbl_8027FDB4;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FDB8;
}
}
