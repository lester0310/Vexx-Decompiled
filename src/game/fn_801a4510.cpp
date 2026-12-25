extern "C" {
extern void *_m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FB0C;
extern const float lbl_8027FB10;
extern const float lbl_8027FB14;

float x_ModAngle__Ff(float);
float x_sin__Ff(float);
void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_sinBeirT360CTBtT2C__Fv() {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float angle = *(float*)(p1 + 0x58) * lbl_8027FB0C * lbl_8027FB10;
    float s = x_sin__Ff(x_ModAngle__Ff(angle));
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p2 + 0x108) < lbl_8027FB14) {
        UpdateEffectiveTime__9CParticleFv(p2);
    }
    float t = *(float*)(p2 + 0x108);
    return s * (t + t);
}
}
