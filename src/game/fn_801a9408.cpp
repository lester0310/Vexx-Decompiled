// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802804D0;
extern const float lbl_802804D4;
extern const float lbl_802804D8;
extern const float lbl_802804DC;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_1o48TsinBtT360C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802804D0) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802804D4 * lbl_802804D8;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802804DC;
}
}
