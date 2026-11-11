// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FA38;
extern const float lbl_8027FA3C;
extern const float lbl_8027FA40;
extern const float lbl_8027FA44;
extern const float lbl_8027FA48;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float fn_801A3FCC(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FA38) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    return x_sin__Ff(x_ModAngle__Ff((*(float*)(p2 + 0x58) * lbl_8027FA40 + *(float*)(p + 0x108) * lbl_8027FA3C) * lbl_8027FA44)) * lbl_8027FA48;
}
}
