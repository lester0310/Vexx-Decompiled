extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280514;
extern const float lbl_80280518;
extern const float lbl_8028051C;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_B1SttdDtmaxCA0o7__Fv() {
    char stack_pad[6];
    (void)stack_pad;
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    char* sub = *(char**)(p + 0x44);
    float limit = *(float*)(sub + 0x7c);
    if (*(float*)(p + 0x108) < lbl_80280514) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float t = *(float*)(p + 0x108);
    char* sub2 = *(char**)(p2 + 0x44);
    float diff = limit - t;
    float scale = *(float*)(sub2 + 0x7c);
    return (lbl_80280518 - diff / scale) + lbl_8028051C;
}
}
