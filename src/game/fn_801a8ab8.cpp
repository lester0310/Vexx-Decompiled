// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802803A4;
extern const float lbl_802803A8;
extern const float lbl_802803AC;
extern const float lbl_802803B0;
extern const float lbl_802803B4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A8AB8(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802803A4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802803A8 * lbl_802803AC;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802803B0 + lbl_802803B4;
}
}
