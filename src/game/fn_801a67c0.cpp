// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FF74;
extern const float lbl_8027FF78;
extern const float lbl_8027FF7C;
extern const float lbl_8027FF80;
extern const float lbl_8027FF84;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o02TsinBtT360CA0o7__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FF74) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FF78 * lbl_8027FF7C;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FF80 + lbl_8027FF84;
}
}
