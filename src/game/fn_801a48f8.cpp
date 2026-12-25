// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FB80;
extern const float lbl_8027FB84;
extern const float lbl_8027FB88;
float x_ModAngle__Ff(float);
float x_cos__Ff(float);

float Formula_8TcosBeirT360C__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = *(float*)(p + 0x58) * lbl_8027FB80 * lbl_8027FB84;
    return x_cos__Ff(x_ModAngle__Ff(f)) * lbl_8027FB88;
}
}
