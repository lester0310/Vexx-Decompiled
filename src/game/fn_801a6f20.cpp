// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280074;
extern const float lbl_80280078;
extern const float lbl_8028007C;
extern const float lbl_80280080;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_cosBtT125CD18__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280074) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_80280078 * lbl_8028007C;
    return x_cos__Ff(x_ModAngle__Ff(f1)) * lbl_80280080;
}
}
