// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280144;
extern const float lbl_80280148;
extern const float lbl_8028014C;
extern const float lbl_80280150;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o15TsinBtT200C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280144) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_80280148 * lbl_8028014C;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280150;
}
}
