// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280570;
extern const float lbl_80280574;
extern const float lbl_80280578;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A99A4(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280570) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_80280574 * lbl_80280578;
    return x_sin__Ff(x_ModAngle__Ff(f1));
}
}
