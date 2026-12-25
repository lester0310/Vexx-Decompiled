extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FA4C;
extern const float lbl_8027FA50;
extern const float lbl_8027FA54;
extern const float lbl_8027FA58;
extern const float lbl_8027FA5C;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_6TcosB7TtAeirT5C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FA4C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = (*(float*)(p + 0x108) * lbl_8027FA50 + *(float*)(q + 0x58) * lbl_8027FA54) * lbl_8027FA58;
    return x_cos__Ff(x_ModAngle__Ff(f)) * lbl_8027FA5C;
}
}
