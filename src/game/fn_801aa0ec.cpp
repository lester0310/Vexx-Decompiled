// NONMATCHING: 136/140 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: fn_801aa0ec | 35 | BLOCKED — same cluster as 9de4 (class 3)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280650;
extern const float lbl_80280654;
extern const float lbl_80280658;
extern const float lbl_8028065C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float fn_801AA0EC(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float c = lbl_80280650;
    if (*(float*)(p + 0x108) < c) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f0 = *(float*)(p + 0x58) * c;
    float f1 = *(float*)(p + 0x108) * lbl_80280654 + f0;
    f1 = f1 * lbl_80280658;
    return x_cos__Ff(x_ModAngle__Ff(f1)) * lbl_8028065C;
}
}
