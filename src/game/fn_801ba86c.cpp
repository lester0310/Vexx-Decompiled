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

void ResetTargets__10CGeneralAiFv(void* self);
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);

static inline float GetHP(const char* self) {
    const char* p200 = *(const char* const*)(self + 0x200);
    return (p200 != 0) ? *(const float*)(p200 + 4) : 0.0f;
}

static inline void Roll(Timer* t) {
    float j = t->jitter;
    float r = x_frand__Fff(-j, j);
    t->duration = t->base + r;
}

static inline void Clamp(Timer* t, float& tmp) {
    tmp = 0.0f;
    float m = max__H1Zf_5x_stdRCX01T1_RCX01(t->duration, tmp);
    t->elapsed = 0.0f;
    t->duration = m;
}

static inline void Setup(Timer* t, const TimerSpec* table, int hp) {
    int idx = hp - 1;
    const TimerSpec* spec = &table[idx];
    float b = spec->base;
    float j = spec->jitter;
    t->base = b;
    t->jitter = j;
}

void EnterAttackJumpMode__Q26Bosses12CMonsterYabuFv(char* self) {
    struct {
        float a, b, c;
        float pad[2];
    } fr;

    ResetTargets__10CGeneralAiFv(self);
    *(float*)(self + 0x690) = lbl_80282A1C;
    const TimerSpec* tbl = (const TimerSpec*)(self + 0x6FC);
    Setup((Timer*)(self + 0x650), tbl, (int)GetHP(self));
    Roll((Timer*)(self + 0x650));
    Clamp((Timer*)(self + 0x650), fr.a);
    const TimerSpec* tbl2 = (const TimerSpec*)(self + 0x724);
    Setup((Timer*)(self + 0x670), tbl2, (int)GetHP(self));
    Roll((Timer*)(self + 0x670));
    Clamp((Timer*)(self + 0x670), fr.b);
    Roll((Timer*)(self + 0x660));
    Clamp((Timer*)(self + 0x660), fr.c);
}
}
