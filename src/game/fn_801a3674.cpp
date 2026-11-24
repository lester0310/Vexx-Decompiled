
extern "C" {
extern char* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F958; // 0.0f
extern const float lbl_8027F95C; // 1.0f

void UpdateEffectiveTime__9CParticleFv(void* particle);

static inline float GetEffectiveTime() {
    char* p = _m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027F958)
        UpdateEffectiveTime__9CParticleFv(p);
    return *(float*)(p + 0x108);
}

float fn_801A3674(void) {
    
    float t0 = GetEffectiveTime();
    float t1 = GetEffectiveTime();
    float t2 = GetEffectiveTime();
    float t3 = GetEffectiveTime();
    float a = (t3 < lbl_8027F95C) ? (t1 * t2) : ((t1 * lbl_8027F958) * t2);
    float t4 = GetEffectiveTime();
    return (t4 >= lbl_8027F95C) ? (a + t0) : (t0 * lbl_8027F958 + a);
}
}
