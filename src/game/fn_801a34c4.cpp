// Vexx (GJXP51) - Span Area 1: fn_801a34c4
// Address: 0x801A34C4 - 0x801A359C (size 0xD8)
// Symbol: Formula_6TtTsinB300TBtTtAeirCC__Fv (Formula_6TtTsinB300TBtTtAeirCC__Fv)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F938;
extern const float lbl_8027F93C;
extern const float lbl_8027F940;
extern const float lbl_8027F944;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_6TtTsinB300TBtTtAeirCC__Fv(void) {
    char stack_pad[20];
    (void)stack_pad;

    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027F938) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f29 = *(float*)(p + 0x108);

    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p2 + 0x108) < lbl_8027F938) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    float f30 = *(float*)(p2 + 0x108);

    char* p3 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p3 + 0x108) < lbl_8027F938) {
        UpdateEffectiveTime__9CParticleFv(p3);
    }
    float f1 = *(float*)(p3 + 0x108);

    char* p4 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float arg = (f30 * f1 + *(float*)(p4 + 0x58)) * lbl_8027F93C * lbl_8027F940;
    return (f29 * lbl_8027F944) * x_sin__Ff(x_ModAngle__Ff(arg));
}
}
