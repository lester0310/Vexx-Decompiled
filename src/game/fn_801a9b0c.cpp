// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802805A0;
extern const float lbl_802805A4;
extern const float lbl_802805A8;
extern const float lbl_802805AC;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_B0o075TsinBtT400CC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802805A0) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802805A4 * lbl_802805A8;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802805AC;
}
}
