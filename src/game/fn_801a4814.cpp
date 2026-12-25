// Vexx (GJXP51) - Span Area 1: fn_801a4814
// Address: 0x801A4814 - 0x801A48A4 (size 0x90)
// Symbol: Formula_cosBeirT360CTBtT44C__Fv (Formula_cosBeirT360CTBtT44C__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FB64;
extern const float lbl_8027FB68;
extern const float lbl_8027FB6C;
extern const float lbl_8027FB70;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_cosBeirT360CTBtT44C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = x_cos__Ff(x_ModAngle__Ff(*(float*)(p1 + 88) * lbl_8027FB64 * lbl_8027FB68));
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p2 + 264) < lbl_8027FB6C) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    return f * (*(float*)(p2 + 264) * lbl_8027FB70);
}
}
