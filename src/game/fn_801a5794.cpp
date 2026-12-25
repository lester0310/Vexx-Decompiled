// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FD74;
extern const float lbl_8027FD78;
extern const float lbl_8027FD7C;
extern const float lbl_8027FD80;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o6AsinBtT40C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FD74) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_8027FD78 * lbl_8027FD7C;
    return x_sin__Ff(x_ModAngle__Ff(f1)) + lbl_8027FD80;
}
}