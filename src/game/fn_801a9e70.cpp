// NONMATCHING: 136/140 instructions (+16 bytes)
// BLOCKER: frame-size
// NOTES: fn_801a9e70 | 35 | BLOCKED — same cluster as 9de4 (class 3)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280608;
extern const float lbl_8028060C;
extern const float lbl_80280610;
extern const float lbl_80280614;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A9E70(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280608) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x58) * lbl_8028060C * lbl_80280610;
    float f31 = *(float*)(p + 0x108);
    f31 = f31 * lbl_80280614;
    return f31 * x_sin__Ff(x_ModAngle__Ff(f1));
}
}
