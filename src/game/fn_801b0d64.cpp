struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        y = f;
        z = f;
        x = f;
    }
};

extern "C" {
extern const float lbl_80281998; // -1.0f
extern const float lbl_8028199C; // 0.0f
extern const float lbl_802819A0; // 7.0f
extern const float lbl_802819A4; // 2.0f

void link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
}

struct Timer {
    float base;
    float jitter;
    float duration;
    float elapsed;

    inline void Reset(float zero) {
        float r = x_frand__Fff(-jitter, jitter);
        duration = base + r;
        float tmp = zero;
        float m = max__H1Zf_5x_stdRCX01T1_RCX01(duration, tmp);
        elapsed = zero;
        duration = m;
    }
};

extern "C" void fn_801B0D64(char* self) {
    volatile char pad[8];
    Timer* t0 = (Timer*)(self + 0x5F4);
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x580, 0);
    Timer* t1 = (Timer*)(self + 0x604);

    *(int*)(self + 0x63C) = 0;
    *(int*)(self + 0x624) = 0;
    *(int*)(self + 0x62C) = 0;
    *(int*)(self + 0x630) = 0;
    *(int*)(self + 0x634) = 0;
    *(int*)(self + 0x638) = 0;
    *(int*)(self + 0x640) = 1;
    *(int*)(self + 0x628) = 1;
    *(float*)(self + 0x5CC) = lbl_80281998;

    float zero = lbl_8028199C;
    ((Vec3*)(self + 0x5D8))->Zero(zero);

    Timer* t2 = (Timer*)(self + 0x614);
    t2->base = lbl_802819A0;
    t2->jitter = lbl_802819A4;

    link__t8safe_ptr1Z6CActorP6CActor(self + 0x5E4, self);

    t0->Reset(zero);
    t1->Reset(zero);
    t2->Reset(zero);

    typedef void (*VFn0)(void*);
    char* vt = *(char**)(self + 0x260);
    ((VFn0)*(void**)(vt + 0x6C4))(self + *(short*)(vt + 0x6C0));
}
