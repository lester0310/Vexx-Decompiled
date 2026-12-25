// Vexx (GJXP51) - Span Area 1: fn_801a3a8c
// Address: 0x801A3A8C - 0x801A3BBC (size 0x130)
// Symbol: Formula_BtL0o3CTB1o2SttdDtmaxCABtGE0o3CTBttdDtmaxA0o1C__Fv (Formula_BtL0o3CTB1o2SttdDtmaxCABtGE0o3CTBttdDtmaxA0o1C__Fv)
//
// Every duration()/effectiveTime() reads the particle pointer afresh; CSE
// merges the loads between calls. The empty do/while emits a loop note that
// ends cse's extended-block path before the last effectiveTime(), which gives
// retail's second `lis` of the particle address (r28/r29). stack_pad
// reproduces the retail 88-byte frame.

extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F988;
extern const float lbl_8027F98C;
extern const float lbl_8027F990;
extern const float lbl_8027F994;

void UpdateEffectiveTime__9CParticleFv(void*);

static inline float duration() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    return *(float*)(*(char**)(p + 0x44) + 0x7C);
}

static inline float effectiveTime(float k) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < k) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return *(float*)(p + 0x108);
}

float Formula_BtL0o3CTB1o2SttdDtmaxCABtGE0o3CTBttdDtmaxA0o1C__Fv(void) {
    float stack_pad[8];
    float k = lbl_8027F988;
    float a = (duration() - effectiveTime(k)) / duration() + lbl_8027F98C;
    float b = lbl_8027F990 - (duration() - effectiveTime(k)) / duration();
    if (!(effectiveTime(k) < lbl_8027F994)) {
        b *= k;
    }
    do {
    } while (0);
    if (!(effectiveTime(k) >= lbl_8027F994)) {
        return a * k + b;
    }
    return b + a;
}
}
