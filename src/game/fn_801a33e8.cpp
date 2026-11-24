
extern "C" {
extern char* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F924; // 0.0f
extern const float lbl_8027F928; // 360.0f
extern const float lbl_8027F92C; // 4.0f
extern const float lbl_8027F930; // 0.0174533f
extern const float lbl_8027F934; // 1.0f

void UpdateEffectiveTime__9CParticleFv(void* particle);
float x_ModAngle__Ff(float rad);
float x_sin__Ff(float rad);

static inline float GetEffectiveTime() {
    char* p = _m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027F924)
        UpdateEffectiveTime__9CParticleFv(p);
    return *(float*)(p + 0x108);
}

float fn_801A33E8() {
    volatile char pad[24];
    float t0 = GetEffectiveTime();
    float ang = ((t0 * lbl_8027F928) * lbl_8027F92C) * lbl_8027F930;
    float num = x_sin__Ff(x_ModAngle__Ff(ang));
    float t1 = GetEffectiveTime();
    float t2 = GetEffectiveTime();
    return num / (t1 * t2 + lbl_8027F934);
}
}
