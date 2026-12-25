class CParticle {
public:
    unsigned char m_pad[0x108];
    float m_time;
};

extern "C" {
extern CParticle* _m_pParticle__23CParticleFormulaHandler;
extern float _ActualTime__23CParticleFormulaHandler;
extern const float lbl_8027F97C;
extern const float lbl_8027F980;
extern const float lbl_8027F984;
void UpdateEffectiveTime__9CParticleFv(void* particle);

float Formula_BtL3o4CTBtsecA2CABtGE3o4CTBttdA2C__Fv(void)
{
    float stack_pad[8];
    (void)stack_pad;
    CParticle* p = _m_pParticle__23CParticleFormulaHandler;
    float duration = *(float*)(*(char**)(p->m_pad + 0x44) + 0x7C);
    if (p->m_time < lbl_8027F97C)
        UpdateEffectiveTime__9CParticleFv(p);

    CParticle* q = _m_pParticle__23CParticleFormulaHandler;
    float remaining = (duration - p->m_time) + lbl_8027F980;
    float actual = _ActualTime__23CParticleFormulaHandler + lbl_8027F980;
    if (q->m_time < lbl_8027F97C)
        UpdateEffectiveTime__9CParticleFv(q);
    if (!(q->m_time < lbl_8027F984))
        actual *= lbl_8027F97C;

    // As in Formula_BtL0o3CTB1o2SttdDtmaxCABtGE0o3CTBttdDtmaxA0o1C__Fv, split the compiler's address reuse across time reads.
    do {} while (0);
    CParticle* r = _m_pParticle__23CParticleFormulaHandler;
    if (r->m_time < lbl_8027F97C)
        UpdateEffectiveTime__9CParticleFv(r);
    if (!(r->m_time >= lbl_8027F984))
        return remaining * lbl_8027F97C + actual;

    // Weight the sum for ProDG's allocator so remaining stays in f29.
    do {
        return actual + remaining;
    } while (0);
}
}
