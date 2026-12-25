// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802800D4;
extern const float lbl_802800D8;
extern const float lbl_802800DC;
extern const float lbl_802800E0;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT150CD20__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802800D4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802800D8 * lbl_802800DC;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802800E0;
}
}
