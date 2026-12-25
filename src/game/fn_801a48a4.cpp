// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FB74;
extern const float lbl_8027FB78;
extern const float lbl_8027FB7C;
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_8TsinBeirT360C__Fv() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = *(float*)(p + 0x58) * lbl_8027FB74 * lbl_8027FB78;
    return x_sin__Ff(x_ModAngle__Ff(f)) * lbl_8027FB7C;
}
}
