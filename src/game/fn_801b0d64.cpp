struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern const float lbl_80281998;
extern float lbl_8028199C;
extern const float lbl_802819A0;
extern const float lbl_802819A4;

int link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor);
float x_frand__Fff(float min, float max);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
}

struct Timer {
    float base;
    float jitter;
    float duration;
    float elapsed;
};

extern "C" void InitializeData__Q26Bosses5CSumoFv(char* self) {

    // Three address-taken arguments and two words of frame padding.
    float storage[5];
    Timer* t0 = (Timer*)(self + 0x5F4);
    link__t8safe_ptr1Z6CActorP6CActor(self + 0x580, 0);
    Timer* t1 = (Timer*)(self + 0x604);

    Timer* t2 = (Timer*)(self + 0x614);
    *(int*)(self + 0x624) = 0;
    *(int*)(self + 0x62C) = 0;
    *(int*)(self + 0x630) = 0;
    *(int*)(self + 0x634) = 0;
    *(int*)(self + 0x638) = 0;
    *(int*)(self + 0x63C) = 0;
    *(int*)(self + 0x628) = 1;
    *(int*)(self + 0x640) = 1;
    *(float*)(self + 0x5CC) = lbl_80281998;
    float zero = lbl_8028199C;
    ((Vec3*)(self + 0x5D8))->Zero(zero);
    *(float*)(self + 0x614) = lbl_802819A0;
    *(float*)(self + 0x618) = lbl_802819A4;

    link__t8safe_ptr1Z6CActorP6CActor(self + 0x5E4, self);

    *(volatile float*)&t0->duration = t0->base + x_frand__Fff(-t0->jitter, t0->jitter);
    *(volatile float*)&storage[0] = zero;
    t0->duration = max__H1Zf_5x_stdRCX01T1_RCX01(t0->duration, storage[0]);
    t0->elapsed = zero;

    *(volatile float*)&t1->duration = t1->base + x_frand__Fff(-t1->jitter, t1->jitter);
    *(volatile float*)&storage[1] = zero;
    t1->duration = max__H1Zf_5x_stdRCX01T1_RCX01(t1->duration, storage[1]);
    t1->elapsed = zero;

    *(volatile float*)&t2->duration = t2->base + x_frand__Fff(-t2->jitter, t2->jitter);
    *(volatile float*)&storage[2] = zero;
    t2->duration = max__H1Zf_5x_stdRCX01T1_RCX01(t2->duration, storage[2]);
    t2->elapsed = zero;

    typedef void (*VFn0)(void*);
    char* vt = *(char**)(self + 0x260);
    ((VFn0)*(void**)(vt + 0x6C4))(self + *(short*)(vt + 0x6C0));
}
