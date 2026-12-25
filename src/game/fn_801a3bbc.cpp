class CParticle {
public:
    unsigned char m_pad[0x108];
    float m_time;
};

extern "C" {
extern CParticle* _m_pParticle__23CParticleFormulaHandler;
extern const float lbl_8027F998;
extern const float lbl_8027F99C;
extern const float lbl_8027F9A0;
void UpdateEffectiveTime__9CParticleFv(void* particle);

float Formula_BtLE1CTtT1o6ABtG1CT1o6__Fv(void);
}

// 0x801A3BBC
extern "C" float Formula_BtLE1CTtT1o6ABtG1CT1o6__Fv(void)
{
    float stack_pad[4];
    (void)stack_pad;

    CParticle* p = _m_pParticle__23CParticleFormulaHandler;
    if (p->m_time < lbl_8027F998)
        UpdateEffectiveTime__9CParticleFv(p);
    float start = p->m_time;

    CParticle* q = _m_pParticle__23CParticleFormulaHandler;
    if (q->m_time < lbl_8027F998)
        UpdateEffectiveTime__9CParticleFv(q);
    float current = q->m_time;

    float value;
    if (current <= lbl_8027F99C)
        value = start * lbl_8027F9A0;
    else
        value = start * lbl_8027F998 * lbl_8027F9A0;

    q = _m_pParticle__23CParticleFormulaHandler;
    if (q->m_time < lbl_8027F998)
        UpdateEffectiveTime__9CParticleFv(q);
    float end = q->m_time;

    float result;
    if (end > lbl_8027F99C)
        result = value + lbl_8027F9A0;
    else
        result = value + lbl_8027F998;
    return result;
}
