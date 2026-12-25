// MATCHED: 63/63 instructions (252 bytes)
// NOTES: retail emits `cror so,eq,gt; bns` for the final ladder, so the
// result must be written through one float variable with the `>=` arm first.
// The retail frame is 0x30; `stack_pad[4]` forces it without emitting code.
// `UpdateEffectiveTime__9CParticleFv` is the retail symbol spelling (the
// class-method form mangles without the trailing `Fv`).

class CParticle {
public:
    unsigned char m_pad[0x108];
    float m_time;
};

extern "C" {
extern CParticle* m_pParticle __asm__("_m_pParticle__23CParticleFormulaHandler");
extern const float lbl_8027F960;
extern const float lbl_8027F964;
extern const float lbl_8027F968;
extern const float lbl_8027F96C;
void UpdateEffectiveTime__9CParticleFv(void* particle);

float Formula_BtL5CTtT3ABtGE5CT15__Fv(void);
}

// 0x801A37A0
extern "C" float Formula_BtL5CTtT3ABtGE5CT15__Fv(void)
{
    float stack_pad[4];
    (void)stack_pad;

    CParticle* p = m_pParticle;
    if (p->m_time < lbl_8027F960)
        UpdateEffectiveTime__9CParticleFv(p);
    float start = p->m_time;

    CParticle* q = m_pParticle;
    if (q->m_time < lbl_8027F960)
        UpdateEffectiveTime__9CParticleFv(q);
    float current = q->m_time;

    float value;
    if (current < lbl_8027F964)
        value = start * lbl_8027F968;
    else
        value = start * lbl_8027F960 * lbl_8027F968;

    q = m_pParticle;
    if (q->m_time < lbl_8027F960)
        UpdateEffectiveTime__9CParticleFv(q);
    float end = q->m_time;

    float result;
    if (end >= lbl_8027F964)
        result = value + lbl_8027F96C;
    else
        result = value + lbl_8027F960;
    return result;
}
