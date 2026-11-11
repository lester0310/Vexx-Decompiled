// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802802DC;
extern const float lbl_802802E0;
extern const float lbl_802802E4;
extern const float lbl_802802E8;

void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A83E8(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802802DC) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f0 = *(float*)(p + 0x108) * lbl_802802E0;
    float f1 = lbl_802802E4;
    return (f1 - f1 / (f0 + f1)) * lbl_802802E8;
}
}
