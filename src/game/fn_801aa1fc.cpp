// Vexx (GJXP51) - Span Area 1: fn_801aa1fc
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280670;
extern const float lbl_80280674;
extern const float lbl_80280678;
extern const float lbl_8028067C;
extern void UpdateEffectiveTime__9CParticleFv(void*);
extern float x_ModAngle__Ff(float);
extern float x_cos__Ff(float);

float Formula_2TcosB50TtAeirT360C__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280670) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float a = *(float*)(p + 0x108) * lbl_80280674 +
              *(float*)((char*)_m_pParticle__23CParticleFormulaHandler + 0x58) * lbl_80280678;
    float r = x_cos__Ff(x_ModAngle__Ff(a * lbl_8028067C));
    return r + r;
}
}
