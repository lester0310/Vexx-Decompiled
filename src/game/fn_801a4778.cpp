// Vexx (GJXP51) - Span Area 1: fn_801a4778
// Address: 0x801A4778 - 0x801A4808 (size 0x90)
// Symbol: Formula_sinBeirT360CTBtT44C__Fv (Formula_sinBeirT360CTBtT44C__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FB50;
extern const float lbl_8027FB54;
extern const float lbl_8027FB58;
extern const float lbl_8027FB5C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_sinBeirT360CTBtT44C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = x_sin__Ff(x_ModAngle__Ff(*(float*)(p1 + 88) * lbl_8027FB50 * lbl_8027FB54));
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p2 + 264) < lbl_8027FB58) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    return f * (*(float*)(p2 + 264) * lbl_8027FB5C);
}
}
