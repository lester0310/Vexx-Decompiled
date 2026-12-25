// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FF2C;
extern const float lbl_8027FF30;
extern const float lbl_8027FF34;
extern const float lbl_8027FF38;
extern const float lbl_8027FF3C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_1o5TsinB360TtAeirT5C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FF2C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f1 = *(float*)(p + 0x108) * lbl_8027FF30 +
               *(float*)(p2 + 0x58) * lbl_8027FF34;
    return x_sin__Ff(x_ModAngle__Ff(f1 * lbl_8027FF38)) * lbl_8027FF3C;
}
}
