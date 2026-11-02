typedef long long s64;

extern "C" s64 fn_8013ACB8(void);

class accum_timer {
public:
    accum_timer(void);
    virtual ~accum_timer(void);
    void Clear(void);
    void StartTiming(void);
    void EndTiming(void);

public:
    int m_Index;
    int m_Count;
    s64 m_History[8];
    s64 m_StartTick;
};

accum_timer::accum_timer(void)
{
    Clear();
}

accum_timer::~accum_timer(void)
{
}

void accum_timer::Clear(void)
{
    for (int i = 0; i < 8; i++) {
        m_History[i] = 0;
    }
    m_Index = 0;
    m_Count = 0;
    m_StartTick = 0;
}

void accum_timer::StartTiming(void)
{
    m_StartTick = fn_8013ACB8();
}

void accum_timer::EndTiming(void)
{
    s64 cur = fn_8013ACB8();
    m_History[m_Index] = cur - m_StartTick;
    m_Index = (m_Index + 1) & 7;
    m_Count++;
    if (m_Count > 8) {
        m_Count = 8;
    }
}
