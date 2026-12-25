// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FE60;
extern const float lbl_8027FE64;
extern const float lbl_8027FE68;
extern const float lbl_8027FE6C;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_12TB1SB1DB8TtA1CCC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FE60) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f0 = *(float*)(p + 0x108) * lbl_8027FE64;
    float f1 = lbl_8027FE68;
    return (f1 - f1 / (f0 + f1)) * lbl_8027FE6C;
}
}
