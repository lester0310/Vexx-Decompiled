extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280384;
extern const float lbl_80280388;
extern const float lbl_8028038C;
extern const float lbl_80280390;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_5TcosB180TtAeirT0C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;

    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float thresh = lbl_80280384;
    if (*(float*)(p + 0x108) < thresh) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = (*(float*)(p + 0x108) * lbl_80280388 + *(float*)(q + 0x58) * thresh) * lbl_8028038C;
    return x_cos__Ff(x_ModAngle__Ff(f)) * lbl_80280390;
}
}
