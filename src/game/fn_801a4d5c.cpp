// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FC04;
extern const float lbl_8027FC08;
extern const float lbl_8027FC0C;
extern const float lbl_8027FC10;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o4TcosB100TtAeiT50C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FC04) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FC08 * lbl_8027FC0C;
    return x_sin__Ff(x_ModAngle__Ff(f1)) + lbl_8027FC10;
}
}