extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8028017C;
extern const float lbl_80280180;
extern const float lbl_80280184;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A76C8(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    volatile int dummy[2];
    if (*(float*)(p + 0x108) < lbl_8028017C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float scale = lbl_80280180;
    return x_sin__Ff(x_ModAngle__Ff(*(float*)(p + 0x108) * scale * lbl_80280184)) * scale;
}
}
