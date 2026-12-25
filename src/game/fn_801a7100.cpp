// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802800B4;
extern const float lbl_802800B8;
extern const float lbl_802800BC;
extern const float lbl_802800C0;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT150CD10__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802800B4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802800B8 * lbl_802800BC;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_802800C0;
}
}
