// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FEF4;
extern const float lbl_8027FEF8;
extern const float lbl_8027FEFC;
extern const float lbl_8027FF00;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float fn_801A6420(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FEF4) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float c1 = lbl_8027FEF8;
    float c2 = lbl_8027FEFC;
    float phase = *(float*)(p2 + 0x58);
    float t = *(float*)(p + 0x108);
    return x_cos__Ff(x_ModAngle__Ff((t * c1 + (phase + phase)) * c2)) * lbl_8027FF00;
}
}
