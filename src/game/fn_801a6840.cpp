// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FF88;
extern const float lbl_8027FF8C;
extern const float lbl_8027FF90;
extern const float lbl_8027FF94;
extern const float lbl_8027FF98;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o75A0o03TsinBtT360C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FF88) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FF8C * lbl_8027FF90;
    return x_sin__Ff(x_ModAngle__Ff(f1)) * lbl_8027FF94 + lbl_8027FF98;
}
}
