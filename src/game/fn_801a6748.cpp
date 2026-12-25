// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FF64;
extern const float lbl_8027FF68;
extern const float lbl_8027FF6C;
extern const float lbl_8027FF70;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBtT360CT0o5__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FF64) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FF68 * lbl_8027FF6C;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FF70;
}
}
