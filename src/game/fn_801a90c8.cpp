// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280484;
extern const float lbl_80280488;
extern const float lbl_8028048C;
extern const float lbl_80280490;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_2TsinB200TtAeirT360C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280484) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = (*(float*)(p + 0x108) * lbl_80280488 +
               *(float*)(q + 0x58) * lbl_8028048C) * lbl_80280490;
    float s = x_sin__Ff(x_ModAngle__Ff(f));
    return s + s;
}
}
