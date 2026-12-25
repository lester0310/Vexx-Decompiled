// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802805D8;
extern const float lbl_802805DC;
extern const float lbl_802805E0;
extern const float lbl_802805E4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_cosBtT30CA0o1__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802805D8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802805DC * lbl_802805E0;
    return x_cos__Ff(x_ModAngle__Ff(f1)) + lbl_802805E4;
}
}
