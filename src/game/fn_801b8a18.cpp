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
extern const float lbl_80282934; // 1.2f

void Setup__9CCreatureFv(void* self);
void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
void RefreshCollisionGeometry__6CActorFv(void* self);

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

void Setup__Q26Bosses12CMonsterYabuFv(char* self) {
    float clampArgs_0, clampArgs_1;
    Setup__9CCreatureFv(self);
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x680, self);

    const TimerSpec* tbl = (const TimerSpec*)(self + 0x6FC);
    Setup((Timer*)(self + 0x650), tbl, (int)GetHP(self));
    Roll((Timer*)(self + 0x650));
    Clamp((Timer*)(self + 0x650), clampArgs_0);
    const TimerSpec* tbl2 = (const TimerSpec*)(self + 0x724);
    Setup((Timer*)(self + 0x670), tbl2, (int)GetHP(self));
    Roll((Timer*)(self + 0x670));
    Clamp((Timer*)(self + 0x670), clampArgs_1);
    *(unsigned int*)(self + 0x44) |= 0x00100000U;
    char* p1FC = *(char**)(self + 0x1FC);
    if (p1FC != 0) {
        Vec3* v = (Vec3*)(p1FC + 0xC8);
        float s = lbl_80282934;
        v->x *= s;
        v->y *= s;
        v->z *= s;
    }
    RefreshCollisionGeometry__6CActorFv(self);
}
}
