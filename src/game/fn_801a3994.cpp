// NONMATCHING: 244/248 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: 25 | `fn_801a3994` | 244/248 | +4 | codegen | `vexx-w15-a`

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern float _ActualTime__23CParticleFormulaHandler;
extern const float lbl_8027F97C;
extern const float lbl_8027F980;
extern const float lbl_8027F984;

void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A3994(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float x = *(float*)(*(char**)(p + 0x44) + 0x7C);
    if (*(float*)(p + 0x108) < lbl_8027F97C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float a = (x - *(float*)(p + 0x108)) + lbl_8027F980;
    float b = _ActualTime__23CParticleFormulaHandler + lbl_8027F980;
    if (*(float*)(q + 0x108) < lbl_8027F97C) {
        UpdateEffectiveTime__9CParticleFv(q);
    }
    if (*(float*)(q + 0x108) >= lbl_8027F984) {
        b = b * lbl_8027F97C;
    }
    char* r = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(r + 0x108) < lbl_8027F97C) {
        UpdateEffectiveTime__9CParticleFv(r);
    }
    if (*(float*)(r + 0x108) < lbl_8027F984) {
        return b + a;
    }
    return a * lbl_8027F97C + b;
}
}
