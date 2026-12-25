// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FCCC;
extern const float lbl_8027FCD0;
extern const float lbl_8027FCD4;
extern const float lbl_8027FCD8;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o3TsinB12TpiTtC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FCCC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FCD0 * lbl_8027FCD4;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FCD8;
}
}
