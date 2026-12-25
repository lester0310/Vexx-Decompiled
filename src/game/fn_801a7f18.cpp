// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280250;
extern const float lbl_80280254;
extern const float lbl_80280258;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_1TcosB100TtAeirT0C__Fv() {
    char stack_pad[6];
    (void)stack_pad;
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float c0 = lbl_80280250;
    if (*(float*)(p + 0x108) < c0) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = (*(float*)(p + 0x108) * lbl_80280254 + *(float*)(q + 0x58) * c0) * lbl_80280258;
    return x_cos__Ff(x_ModAngle__Ff(f));
}
}
