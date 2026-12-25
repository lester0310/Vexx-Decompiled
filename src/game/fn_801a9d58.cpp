extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_BtT3CTsinBeirT360C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;

    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < 0.0f) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    char* q = (char*)_m_pParticle__23CParticleFormulaHandler;
    float f = *(float*)(q + 0x58) * 360.0f * 0.017453292f;
    float amp = *(float*)(p + 0x108);
    return (amp * 3.0f) * x_sin__Ff(x_ModAngle__Ff(f));
}
}
