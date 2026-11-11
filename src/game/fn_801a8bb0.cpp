// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802803C8;
extern const float lbl_802803CC;
extern const float lbl_802803D0;
extern const float lbl_802803D4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A8BB0(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802803C8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802803CC * lbl_802803D0;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802803D4;
}
}
