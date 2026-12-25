// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8028057C;
extern const float lbl_80280580;
extern const float lbl_80280584;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_2TsinBtT300C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8028057C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float s = x_sin__Ff(x_ModAngle__Ff(*(float*)(p + 0x108) * lbl_80280580 * lbl_80280584));
    return s + s;
}
}
