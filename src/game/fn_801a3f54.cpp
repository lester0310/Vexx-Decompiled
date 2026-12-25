// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FA28;
extern const float lbl_8027FA2C;
extern const float lbl_8027FA30;
extern const float lbl_8027FA34;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_cosBtT250CT1o5__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FA28) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FA2C * lbl_8027FA30;
    return x_cos__Ff(x_ModAngle__Ff(f1)) * lbl_8027FA34;
}
}
