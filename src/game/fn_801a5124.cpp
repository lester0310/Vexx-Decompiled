// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FC88;
extern const float lbl_8027FC8C;
extern const float lbl_8027FC90;
extern const float lbl_8027FC94;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_3TB1SB1DB30TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FC88) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FC8C * lbl_8027FC90;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FC94;
}
}
