// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280244;
extern const float lbl_80280248;
extern const float lbl_8028024C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A7E98(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float thresh = lbl_80280244;
    volatile int dummy[2];
    if (*(float*)(p + 0x108) < thresh) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* h = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f1 = (*(float*)(p + 0x108) * lbl_80280248 + *(float*)(h + 0x58) * thresh) * lbl_8028024C;
    return x_sin__Ff(x_ModAngle__Ff(f1));
}
}
