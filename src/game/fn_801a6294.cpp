// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FEC8;
extern const float lbl_8027FECC;
extern const float lbl_8027FED0;
extern const float lbl_8027FED4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_cosBeirT360CTBtT22C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = x_cos__Ff(x_ModAngle__Ff(*(float*)(p1 + 88) * lbl_8027FEC8 * lbl_8027FECC));
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p2 + 264) < lbl_8027FED0) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    return f * (*(float*)(p2 + 264) * lbl_8027FED4);
}
}
