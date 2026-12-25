// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FAC8;
extern const float lbl_8027FACC;
extern const float lbl_8027FAD0;
extern const float lbl_8027FAD4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_BsinBtT160CCT0o2__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FAC8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FACC * lbl_8027FAD0;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FAD4;
}
}
