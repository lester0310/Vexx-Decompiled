// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FA80;
extern const float lbl_8027FA84;
extern const float lbl_8027FA88;
extern const float lbl_8027FA8C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_10TsinBtT45C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FA80) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FA84 * lbl_8027FA88;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FA8C;
}
}
