// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FED8;
extern const float lbl_8027FEDC;
extern const float lbl_8027FEE0;
extern const float lbl_8027FEE4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_3o3TsinB2100TtAeirC__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FED8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* h = (char*)_m_pParticle__23CParticleFormulaHandler;
    float phase = *(float*)(h + 0x58);
    float f1 = (*(float*)(p + 0x108) * lbl_8027FEDC + phase) * lbl_8027FEE0;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FEE4;
}
}
