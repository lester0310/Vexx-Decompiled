
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
void UpdateEffectiveTime__9CParticleFv(void*);
float x_ModAngle__Ff(float);
float x_sin__Ff(float);

float Formula_BtT14CTsinBeirT360C__Fv(void) {
    char stack_pad[6];
    (void)stack_pad;
    char* p1 = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p1 + 264) < 0.0f) {
        UpdateEffectiveTime__9CParticleFv(p1);
    }
    char* p2 = (char*)_m_pParticle__23CParticleFormulaHandler;
    float t = *(float*)(p1 + 264);
    float angle = *(float*)(p2 + 88) * 360.0f * 0.017453292f;
    return (t * 14.0f) * x_sin__Ff(x_ModAngle__Ff(angle));
}
}
