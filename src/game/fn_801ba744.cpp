
extern "C" {
extern const float lbl_80282A18;
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
}

struct Timer {
    float m_Base;
    float m_Jitter;
    float m_Duration;
    float m_Elapsed;

    inline void ResetWithVal(float zero) {
        float randVal = x_frand__Fff(-m_Jitter, m_Jitter);
        m_Duration = m_Base + randVal;
        float tmp = zero;
        float m = max__H1Zf_5x_stdRCX01T1_RCX01(m_Duration, tmp);
        m_Elapsed = zero;
        m_Duration = m;
    }
};

extern "C" void fn_801BA744(char* self) {
    Timer* t0 = (Timer*)(self + 0x640);
    Timer* t1 = (Timer*)(self + 0x650);
    Timer* t2 = (Timer*)(self + 0x660);
    Timer* t3 = (Timer*)(self + 0x670);

    float randVal = x_frand__Fff(-t0->m_Jitter, t0->m_Jitter);
    t0->m_Duration = t0->m_Base + randVal;
    float zero = lbl_80282A18;
    float tmp = zero;
    float m = max__H1Zf_5x_stdRCX01T1_RCX01(t0->m_Duration, tmp);
    t0->m_Elapsed = zero;
    t0->m_Duration = m;

    t1->ResetWithVal(zero);
    t2->ResetWithVal(zero);
    t3->ResetWithVal(zero);
}
