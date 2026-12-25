extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FF18;
extern const float lbl_8027FF1C;
extern const float lbl_8027FF20;
extern const float lbl_8027FF24;
extern const float lbl_8027FF28;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_0o9TcosB360TtAeirT5C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FF18) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = (*(float*)(p + 0x108) * lbl_8027FF1C + *(float*)(q + 0x58) * lbl_8027FF20) * lbl_8027FF24;
    return x_cos__Ff(x_ModAngle__Ff(f)) * lbl_8027FF28;
}
}
