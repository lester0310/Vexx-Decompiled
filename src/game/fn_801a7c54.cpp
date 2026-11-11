// Vexx (GJXP51)
extern "C" {
extern void* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_80280204;
extern const float lbl_80280208;
void UpdateEffectiveTime__9CParticleFv(void*);

float fn_801A7C54() {
    char* p = (char*)_m_pParticle__23CParticleFormulaHandler;
    if (*(float*)(p + 0x108) < lbl_80280204) {
        UpdateEffectiveTime__9CParticleFv(p);
    }
    return *(float*)(p + 0x108) * lbl_80280208;
}
}
