// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802800F4;
extern const float lbl_802800F8;
extern const float lbl_802800FC;
extern const float lbl_80280100;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_cosBtT175CD15__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802800F4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802800F8 * lbl_802800FC;
    return x_cos__Ff(x_ModAngle__Ff(f1)) * lbl_80280100;
}
}
