extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FF04;
extern const float lbl_8027FF08;
extern const float lbl_8027FF0C;
extern const float lbl_8027FF10;
extern const float lbl_8027FF14;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_2o1TsinB360TtAeirT5C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FF04) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = (*(float*)(p + 0x108) * lbl_8027FF08 + *(float*)(q + 0x58) * lbl_8027FF0C) * lbl_8027FF10;
    return x_sin__Ff(x_ModAngle__Ff(f)) * lbl_8027FF14;
}
}
