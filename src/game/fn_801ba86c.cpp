struct TimerSpec {
    float base;
    float jitter;
};

struct Timer {
    float base;
    float jitter;
    float duration;
    float elapsed;
};

extern "C" {
extern const float lbl_80282A1C; // -1.0f
extern float lbl_80282A20;       // 0.0f

void fn_801CF960(void* self);
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

static inline float GetHP(const char* self, float fallback) {
    const char* p200 = *(const char* const*)(self + 0x200);
    return (p200 != 0) ? *(const float*)(p200 + 4) : fallback;
}

static inline void SetupAndReset(Timer* t, const TimerSpec* table, int hp) {
    const TimerSpec* spec = &table[hp - 1];
    float b = spec->base;
    float j = spec->jitter;
    t->base = b;
    t->jitter = j;
    float r = x_frand__Fff(-j, j);
    t->duration = t->base + r;
    float zero = lbl_80282A20;
    float tmp = zero;
    float m = max__H1Zf_5x_stdRCX01T1_RCX01(t->duration, tmp);
    t->elapsed = zero;
    t->duration = m;
}

void fn_801BA86C(char* self) {
    fn_801CF960(self);
    *(float*)(self + 0x690) = lbl_80282A1C;

    SetupAndReset((Timer*)(self + 0x650), (const TimerSpec*)(self + 0x6FC), (int)GetHP(self, lbl_80282A20));

    Timer* tMid = (Timer*)(self + 0x660);
    SetupAndReset((Timer*)(self + 0x670), (const TimerSpec*)(self + 0x724), (int)GetHP(self, lbl_80282A20));

    float j = tMid->jitter;
    float r = x_frand__Fff(-j, j);
    tMid->duration = tMid->base + r;
    float zero = lbl_80282A20;
    float tmp = zero;
    float m = max__H1Zf_5x_stdRCX01T1_RCX01(tMid->duration, tmp);
    tMid->elapsed = zero;
    tMid->duration = m;
}
}
