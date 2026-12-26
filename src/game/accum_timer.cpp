// INFERRED: the file name, from the class.
typedef long long s64;

extern "C" s64 x_GetTimerTicks__Fv(void);
extern "C" void __builtin_delete(void* p);

class accum_timer {
public:
    accum_timer(void);
    ~accum_timer(void) {}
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

extern "C" void __dt__11accum_timerFv(accum_timer* self, int flags)
{
    if (flags & 1) {
        __builtin_delete(self);
    }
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
    m_StartTick = x_GetTimerTicks__Fv();
}

void accum_timer::EndTiming(void)
{
    s64 cur = x_GetTimerTicks__Fv();
    m_History[m_Index] = cur - m_StartTick;
    m_Index = (m_Index + 1) & 7;
    m_Count++;
    if (m_Count > 8) {
        m_Count = 8;
    }
}
