// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FE4C;
extern const float lbl_8027FE50;
extern const float lbl_8027FE54;
extern const float lbl_8027FE58;
extern const float lbl_8027FE5C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_12SsinBtT80CT8__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FE4C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FE50 * lbl_8027FE54;
    return lbl_8027FE5C - x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FE58;
}
}
