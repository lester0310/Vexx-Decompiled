// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802800C4;
extern const float lbl_802800C8;
extern const float lbl_802800CC;
extern const float lbl_802800D0;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT100CD17__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802800C4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802800C8 * lbl_802800CC;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802800D0;
}
}
