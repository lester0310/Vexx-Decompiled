extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FB98;
extern const float lbl_8027FB9C;
extern const float lbl_8027FBA0;
extern const float lbl_8027FBA4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_tT32TsinBeirT360C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;

    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FB98) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = *(float*)(q + 0x58) * lbl_8027FB9C * lbl_8027FBA0;
    float amp = *(float*)(p + 0x108);
    return (amp * lbl_8027FBA4) * x_sin__Ff(x_ModAngle__Ff(f));
}
}
