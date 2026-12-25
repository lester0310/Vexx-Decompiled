// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280028;
extern const float lbl_8028002C;
extern const float lbl_80280030;
extern const float lbl_80280034;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT200CD4__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280028) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8028002C * lbl_80280030;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280034;
}
}
