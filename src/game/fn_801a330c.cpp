
extern "C" {
extern char* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F910; // 0.0f
extern const float lbl_8027F914; // 360.0f
extern const float lbl_8027F918; // 4.0f
extern const float lbl_8027F91C; // 0.0174533f
extern const float lbl_8027F920; // 1.0f

void UpdateEffectiveTime__9CParticleFv(void* particle);
float x_ModAngle__Ff(float rad);
float x_cos__Ff(float rad);

static inline float GetEffectiveTime() {
    char* p = _m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027F910)
        UpdateEffectiveTime__9CParticleFv(p);
    return *(float*)(p + 0x108);
}

float fn_801A330C() {
    volatile char pad[24];
    float t0 = GetEffectiveTime();
    float ang = ((t0 * lbl_8027F914) * lbl_8027F918) * lbl_8027F91C;
    float num = x_cos__Ff(x_ModAngle__Ff(ang));
    float t1 = GetEffectiveTime();
    float t2 = GetEffectiveTime();
    return num / (t1 * t2 + lbl_8027F920);
}
}
