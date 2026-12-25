// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FFE8;
extern const float lbl_8027FFEC;
extern const float lbl_8027FFF0;
extern const float lbl_8027FFF4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT600CD4__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FFE8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FFEC * lbl_8027FFF0;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FFF4;
}
}
