// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027FA74;
extern const float lbl_8027FA78;
extern const float lbl_8027FA7C;

void UpdateEffectiveTime__9CParticleFv(void*);

float Formula_1SBtT0o1C__Fv(void) {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_8027FA74) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return lbl_8027FA7C - *(float*)(p + 0x108) * lbl_8027FA78;
}
}
