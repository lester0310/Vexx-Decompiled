// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280394;
extern const float lbl_80280398;
extern const float lbl_8028039C;
extern const float lbl_802803A0;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A8A40(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280394) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_80280398 * lbl_8028039C;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802803A0 + lbl_802803A0;
}
}