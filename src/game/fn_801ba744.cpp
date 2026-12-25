// MATCHING: 74/74 instructions.
// - Timer pointers go through a trivial static inline (AsTimer): the inlined
//   return value hides the pointer's alias base at sched1, so each tmp stack
//   store stays after the m_Duration store (output dependence), as in retail.
// - Leading Locals struct (4 temps + int pad[2]) gives the 64-byte frame with
//   the temps at 8..20(r1).
// - Constant read through a hoisted pointer after the first m_Duration store
//   keeps retail's late `lfs f31` (csun_setup lever); extern is mutable.
extern "C" {
extern float lbl_80282A18;
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
}

struct Locals {
    float t[4];
    int pad[2];
};

struct Timer {
    float m_Base;
    float m_Jitter;
    float m_Duration;
    float m_Elapsed;

    inline void Reset(float zero, float& tmp) {
        float randVal = x_frand__Fff(-m_Jitter, m_Jitter);
        m_Duration = m_Base + randVal;
        tmp = zero;
        float m = max__H1Zf_5x_stdRCX01T1_RCX01(m_Duration, tmp);
        m_Elapsed = zero;
        m_Duration = m;
    }
};

static inline Timer* AsTimer(char* p) { return (Timer*)p; }

extern "C" void ExitAriseMode__Q26Bosses12CMonsterYabuFv(char* self) {
    Locals l;
    Timer* t0 = AsTimer(self + 0x640);
    Timer* t1 = AsTimer(self + 0x650);
    Timer* t2 = AsTimer(self + 0x660);
    Timer* t3 = AsTimer(self + 0x670);

    float randVal = x_frand__Fff(-t0->m_Jitter, t0->m_Jitter);
    t0->m_Duration = t0->m_Base + randVal;
    const float* pz = &lbl_80282A18;
    float zero = *pz;
    l.t[0] = zero;
    float m = max__H1Zf_5x_stdRCX01T1_RCX01(t0->m_Duration, l.t[0]);
    t0->m_Elapsed = zero;
    t0->m_Duration = m;

    t1->Reset(zero, l.t[1]);
    t2->Reset(zero, l.t[2]);
    t3->Reset(zero, l.t[3]);
}
