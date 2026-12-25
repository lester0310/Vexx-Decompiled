// Vexx (GJXP51) - Span Area 1: fn_801a6080
// Address: 0x801A6080 - 0x801A6110 (size 0x90)
// Symbol: Formula_sinBeirT360CTBtT3C__Fv (Formula_sinBeirT360CTBtT3C__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FE8C;
extern const float lbl_8027FE90;
extern const float lbl_8027FE94;
extern const float lbl_8027FE98;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBeirT360CTBtT3C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = x_sin__Ff(x_ModAngle__Ff(*(float*)(p1 + 88) * lbl_8027FE8C * lbl_8027FE90));
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p2 + 264) < lbl_8027FE94) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    return f * (*(float*)(p2 + 264) * lbl_8027FE98);
}
}
