// NONMATCHING: 248/252 instructions (+16 bytes)
// BLOCKER: codegen
// NOTES: ## fn_801a37a0

class CParticle {
public:
    void UpdateEffectiveTime();
    unsigned char m_pad[0x108];
    float m_time;
};

extern CParticle* m_pParticle __asm__("_m_pParticle__23CParticleFormulaHandler");

extern "C" {
extern const float lbl_8027F960;
extern const float lbl_8027F964;
extern const float lbl_8027F968;
extern const float lbl_8027F96C;
}

// 0x801A37A0
extern "C" float fn_801A37A0(void)
{
    CParticle* p = m_pParticle;
    if (p->m_time < lbl_8027F960)
        p->UpdateEffectiveTime();
    float start = p->m_time;

    CParticle* q = m_pParticle;
    if (q->m_time < lbl_8027F960)
        q->UpdateEffectiveTime();
    float current = q->m_time;

    float value;
    if (current < lbl_8027F964)
        value = start * lbl_8027F968;
    else
        value = start * lbl_8027F960 * lbl_8027F968;

    q = m_pParticle;
    if (q->m_time < lbl_8027F960)
        q->UpdateEffectiveTime();
    float end = q->m_time;

    if (end < lbl_8027F964)
        return value + lbl_8027F960;
    float extra = lbl_8027F96C;
    return value + extra;
}
