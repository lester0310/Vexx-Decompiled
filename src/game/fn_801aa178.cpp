// Vexx (GJXP51) - Span Area 1: fn_801aa178
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280660;
extern const float lbl_80280664;
extern const float lbl_80280668;
extern const float lbl_8028066C;
extern void UpdateEffectiveTime__9CParticleFv(void*);
extern float x_ModAngle__Ff(float);
extern float x_sin__Ff(float);

float Formula_2TsinB50TtAeirT360C__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280660) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float a = *(float*)(p + 0x108) * lbl_80280664 +
              *(float*)((char*)_m_pParticle__23CParticleFormulaHandler + 0x58) * lbl_80280668;
    float r = x_sin__Ff(x_ModAngle__Ff(a * lbl_8028066C));
    return r + r;
}
}
