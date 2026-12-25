// Vexx (GJXP51) - Formula_BtL1CTtTtABtGE1CTt__Fv
//
// Matching notes:
// - The zero constant is read into a local `z` and passed to the inline
//   GetT(), so its value (not its address) stays in a callee-saved FPR
//   across the first four calls; the tail re-reads it into `z2`.
// - `a` is a separate variable from t2, so expand keeps `t1 * t2` operand
//   order (fmuls f31,f29,f31).
// - The else arm sits in a `do {} while (0)`: the loop notes double the
//   REG_N_REFS weight of a/t2 there, so global-alloc ranks them above `z`
//   and gives t2/a f31 and z f30 (retail).
// - -mps-float supplies retail's extra paired-single FPR save space (88).

extern "C" {
extern char* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F958; // 0.0f
extern const float lbl_8027F95C; // 1.0f

void UpdateEffectiveTime__9CParticleFv(void* particle);

static inline float GetT(float z) {
    char* p = _m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < z)
        UpdateEffectiveTime__9CParticleFv(p);
    return *(float*)(p + 0x108);
}

float Formula_BtL1CTtTtABtGE1CTt__Fv(void) {
    float z = lbl_8027F958;
    float t0 = GetT(z);
    float t1 = GetT(z);
    float t2 = GetT(z);
    float t3 = GetT(z);
    float a;
    if (t3 < lbl_8027F95C) {
        a = t1 * t2;
    } else {
        do {
            a = (t1 * z) * t2;
        } while (0);
    }
    float z2 = lbl_8027F958;
    float t4 = GetT(z2);
    return (t4 >= lbl_8027F95C) ? (a + t0) : (t0 * z2 + a);
}
}
