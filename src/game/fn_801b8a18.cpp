struct Vec3 {
    float x, y, z;
};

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
extern float lbl_80282930;       // 0.0f
extern const float lbl_80282934; // 1.2f

void fn_801C3A0C(void* self);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
void fn_800D11F8(void* self);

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
    float zero = lbl_80282930;
    float tmp = zero;
    float m = max__H1Zf_5x_stdRCX01T1_RCX01(t->duration, tmp);
    t->elapsed = zero;
    t->duration = m;
}

void fn_801B8A18(char* self) {
    fn_801C3A0C(self);
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x680, self);

    SetupAndReset((Timer*)(self + 0x650), (const TimerSpec*)(self + 0x6FC), (int)GetHP(self, lbl_80282930));
    SetupAndReset((Timer*)(self + 0x670), (const TimerSpec*)(self + 0x724), (int)GetHP(self, lbl_80282930));

    *(unsigned int*)(self + 0x44) |= 0x00100000U;
    char* p1FC = *(char**)(self + 0x1FC);
    if (p1FC != 0) {
        Vec3* v = (Vec3*)(p1FC + 0xC8);
        float s = lbl_80282934;
        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
    fn_800D11F8(self);
}
}
