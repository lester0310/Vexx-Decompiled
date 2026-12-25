// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FEB8;
extern const float lbl_8027FEBC;
extern const float lbl_8027FEC0;
extern const float lbl_8027FEC4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBeirT360CTBtT22C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = x_sin__Ff(x_ModAngle__Ff(*(float*)(p1 + 88) * lbl_8027FEB8 * lbl_8027FEBC));
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p2 + 264) < lbl_8027FEC0) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    return f * (*(float*)(p2 + 264) * lbl_8027FEC4);
}
}
