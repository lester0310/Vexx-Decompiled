extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FBA8;
extern const float lbl_8027FBAC;
extern const float lbl_8027FBB0;
extern const float lbl_8027FBB4;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_tT32TcosBeirT360C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;

    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FBA8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = *(float*)(q + 0x58) * lbl_8027FBAC * lbl_8027FBB0;
    float amp = *(float*)(p + 0x108);
    return (amp * lbl_8027FBB4) * x_cos__Ff(x_ModAngle__Ff(f));
}
}
