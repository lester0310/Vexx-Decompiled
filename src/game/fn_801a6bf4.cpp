// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280008;
extern const float lbl_8028000C;
extern const float lbl_80280010;
extern const float lbl_80280014;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_cosBtT300CD4__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280008) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8028000C * lbl_80280010;
    return x_cos__Ff(x_ModAngle__Ff(f1)) * lbl_80280014;
}
}
