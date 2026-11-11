// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280158;
extern const float lbl_8028015C;
extern const float lbl_80280160;
extern const float lbl_80280164;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A75CC(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280158) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8028015C * lbl_80280160;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280164;
}
}
