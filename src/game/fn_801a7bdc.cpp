// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802801F4;
extern const float lbl_802801F8;
extern const float lbl_802801FC;
extern const float lbl_80280200;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_4TsinBtT360C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802801F4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802801F8 * lbl_802801FC;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_80280200;
}
}
