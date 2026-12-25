extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FEE8;
extern const float lbl_8027FEEC;
extern const float lbl_8027FEF0;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_2TsinB3100TtAeirT2C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FEE8) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float offset = *(float*)(p2 + 0x58);
    float angle = (*(float*)(p + 0x108) * lbl_8027FEEC + (offset + offset)) * lbl_8027FEF0;
    float s = x_sin__Ff(x_ModAngle__Ff(angle));
    return s + s;
}
}
