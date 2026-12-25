// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802802C0;
extern const float lbl_802802C4;
extern const float lbl_802802C8;
extern const float lbl_802802CC;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o5TsinBtT3600C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802802C0) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802802C4 * lbl_802802C8;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802802CC;
}
}
