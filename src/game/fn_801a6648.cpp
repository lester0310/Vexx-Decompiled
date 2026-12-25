// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FF40;
extern const float lbl_8027FF44;
extern const float lbl_8027FF48;
extern const float lbl_8027FF4C;
extern const float lbl_8027FF50;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_1o5TcosB360TtAeirT5C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FF40) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f1 = *(float*)(p + 0x108) * lbl_8027FF44 +
               *(float*)(p2 + 0x58) * lbl_8027FF48;
    return x_cos__Ff(x_ModAngle__Ff(f1 * lbl_8027FF4C)) * lbl_8027FF50;
}
}
