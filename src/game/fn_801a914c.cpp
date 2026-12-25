// Vexx (GJXP51) - Span Area 1: fn_801a914c
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280494;
extern const float lbl_80280498;
extern const float lbl_8028049C;
extern const float lbl_802804A0;
extern void UpdateEffectiveTime__9CParticleFv(void*);
extern float x_ModAngle__Ff(float);
extern float x_cos__Ff(float);

float Formula_2TcosB200TtAeirT360C__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280494) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float a = *(float*)(p + 0x108) * lbl_80280498 +
              *(float*)((char*)_m_pParticle__23CParticleFormulaHandler + 0x58) * lbl_8028049C;
    float r = x_cos__Ff(x_ModAngle__Ff(a * lbl_802804A0));
    return r + r;
}
}
