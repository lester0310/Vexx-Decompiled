// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8028033C;
extern const float lbl_80280340;
extern const float lbl_80280344;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_2TsinBtT360C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8028033C) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float s = x_sin__Ff(x_ModAngle__Ff(*(float*)(p + 0x108) * lbl_80280340 * lbl_80280344));
    return s + s;
}
}
