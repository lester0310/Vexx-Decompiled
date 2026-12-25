extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_0o4TsinB1020TtAeirT0C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float zero = 0.0f;
    if (*(float*)(p1 + 264) < zero) {
        UpdateEffectiveTime__9CParticleFv(p1);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float angle = *(float*)(p1 + 264) * 1020.0f + *(float*)(p2 + 88) * zero;
    return x_sin__Ff(x_ModAngle__Ff(angle * 0.017453292f)) * 0.4f;
}
}
