// NONMATCHING: 78/76 instructions (-8 bytes)
// BLOCKER: register-matrix
// NOTES: retail saves f28+r28

// Vexx (GJXP51) - Span Area 1: fn_801a3a8c
// Address: 0x801A3A8C - 0x801A3BBC (size 0x130)
// Symbol: fn_801A3A8C (fn_801A3A8C)

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F988;
extern const float lbl_8027F98C;
extern const float lbl_8027F990;
extern const float lbl_8027F994;

void UpdateEffectiveTime__9CParticleFv(void*);

static inline char* particle() {
    return (char*)_m_pParticle__23CParticleFormulaHandler;
}

static inline float duration(char* p) {
    return *(float*)(*(char**)(p + 0x44) + 0x7C);
}

static inline float effectiveTime(char* p) {
    float t = *(float*)(p + 0x108);
    if (t < lbl_8027F988) {
        UpdateEffectiveTime__9CParticleFv(p);
        t = *(float*)(p + 0x108);
    }
    return t;
}

float fn_801A3A8C(void) {
    float d = duration(particle());
    float t0 = effectiveTime(particle());
    float a = (d - t0) / duration(particle()) + lbl_8027F98C;

    float t1 = effectiveTime(particle());
    float b = lbl_8027F990 - (d - t1) / duration(particle());

    float t2 = effectiveTime(particle());
    if (t2 >= lbl_8027F994) {
        b *= lbl_8027F988;
    }

    float t3 = effectiveTime(particle());
    if (t3 >= lbl_8027F994) {
        return b + a;
    }
    return a * lbl_8027F988 + b;
}
}
