// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802802F4;
extern const float lbl_802802F8;
extern const float lbl_802802FC;
extern const float lbl_80280300;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_5TsinBtT180C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802802F4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802802F8 * lbl_802802FC;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280300;
}
}
