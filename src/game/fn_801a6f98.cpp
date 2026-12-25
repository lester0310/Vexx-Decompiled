// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280084;
extern const float lbl_80280088;
extern const float lbl_8028008C;
extern const float lbl_80280090;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT150CD17__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280084) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_80280088 * lbl_8028008C;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280090;
}
}
