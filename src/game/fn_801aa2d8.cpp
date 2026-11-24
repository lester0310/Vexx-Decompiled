extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280688;
extern const float lbl_8028068C;
extern const float lbl_80280690;

void UpdateEffectiveTime__9CParticleFv(void* p);

float fn_801AA2D8() {
    volatile char pad[16];

    void* p31 = _m_pParticle__23CParticleFormulaHandler;
    float limit = lbl_80280688;
    if (*(float*)((char*)p31 + 264) < limit) {
        UpdateEffectiveTime__9CParticleFv(p31);
    }

    void* p30 = _m_pParticle__23CParticleFormulaHandler;
    float t31 = *(float*)((char*)p31 + 264);
    if (*(float*)((char*)p30 + 264) < limit) {
        UpdateEffectiveTime__9CParticleFv(p30);
    }

    float t30 = *(float*)((char*)p30 + 264);
    float res;
    if (t30 < lbl_8028068C) {
        res = t31 * lbl_80280690;
    } else {
        res = (t31 * limit) * lbl_80280690;
    }
    return res;
}
}
