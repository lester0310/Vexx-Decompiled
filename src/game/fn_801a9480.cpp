// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_802804E0;
extern const float lbl_802804E4;
extern const float lbl_802804E8;
extern const float lbl_802804EC;

void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_1o48TcosBtT360C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_802804E0) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    float f1 = *(float*)(p + 0x108) * lbl_802804E4 * lbl_802804E8;
    return x_cos__Ff(x_ModAngle__Ff(f1)) * lbl_802804EC;
}
}
