extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FD10;
extern const float lbl_8027FD14;
extern const float lbl_8027FD20;
extern const float lbl_8027FD24;
extern const float lbl_8027FD28;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_0o4TcosB100TtAeiT50C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FD10) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float v = (*(float*)(p + 0x108) * lbl_8027FD14
               + (float)*(int*)(q + 0x54) * lbl_8027FD20)
              * lbl_8027FD24;
    return x_cos__Ff(x_ModAngle__Ff(v)) * lbl_8027FD28;
}
}
