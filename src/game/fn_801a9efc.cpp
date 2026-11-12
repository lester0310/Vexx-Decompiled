// NONMATCHING: 136/140 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: fn_801a9efc | 35 | BLOCKED — same cluster as 9de4 (class 3)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280618;
extern const float lbl_8028061C;
extern const float lbl_80280620;
extern const float lbl_80280624;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float fn_801A9EFC(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280618) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x58) * lbl_8028061C * lbl_80280620;
    float f31 = *(float*)(p + 0x108);
    f31 = f31 * lbl_80280624;
    return f31 * x_cos__Ff(x_ModAngle__Ff(f1));
}
}
