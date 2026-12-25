// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280588;
extern const float lbl_8028058C;
extern const float lbl_80280590;
extern const float lbl_80280594;
extern const float lbl_80280598;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_1A12TsinBtT25C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280588) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8028058C * lbl_80280590;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280594 + lbl_80280598;
}
}
