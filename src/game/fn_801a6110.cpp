// Vexx (GJXP51) - Span Area 1: fn_801a6110
// Address: 0x801A6110 - 0x801A61A0 (size 0x90)
// Symbol: Formula_cosBeirT360CTBtT3C__Fv (Formula_cosBeirT360CTBtT3C__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FE9C;
extern const float lbl_8027FEA0;
extern const float lbl_8027FEA4;
extern const float lbl_8027FEA8;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_cosBeirT360CTBtT3C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = x_cos__Ff(x_ModAngle__Ff(*(float*)(p1 + 88) * lbl_8027FE9C * lbl_8027FEA0));
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p2 + 264) < lbl_8027FEA4) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    return f * (*(float*)(p2 + 264) * lbl_8027FEA8);
}
}
