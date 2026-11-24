struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C2CC; // 0.0f
extern const float lbl_8027C2D0; // 0.5f
extern const float lbl_8027C2D4; // 0.01f

int fn_801EEE18(void* sub);
void fn_801EA1A4(void* sub, int idx, float val);
int fn_80188234(void* self, float arg);
int fn_801E9E6C(void* sub);
void fn_801966B8(void* self);
void fn_80174920(void* self);
void ForwardInWorld__6CActorCFv(Vec3* out, const void* self);
void AddPhysics__6CActorFv(void* self);

void fn_801885CC(char* self, const float* arg) {
    if (fn_801EEE18(self + 0xF68) != 0)
        return;

    float zero = lbl_8027C2CC;
    float stickX = *(float*)(self + 0x5A4);
    if (stickX < zero)
        stickX = -stickX;

    typedef void (*VFn)(void*, int);
    if (stickX < lbl_8027C2D0) {
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 38);
        return;
    }

    float val = *arg;
    float absVal = (val < zero) ? -val : val;
    if (absVal < lbl_8027C2D4)
        return;

    char* sub = self + 0x3804;
    fn_801EA1A4(sub, *(int*)(self + 0xA64), val);

    int done = 0;
    if (fn_80188234(self, zero) == 0) {
        done = (fn_801E9E6C(sub) != 0);
        if (done) {
            fn_801966B8(self);
            fn_80174920(self);
        }
    }

    if (!done) {
        Vec3 v;
        volatile char pad[4];
        char* vt = *(char**)(self + 0x260);
        ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 30);

        ForwardInWorld__6CActorCFv(&v, self);
        v.x = -v.x * *(float*)(self + 0x434);
        v.y = *(float*)(self + 0x438);
        v.z = -v.z * *(float*)(self + 0x43C);

        if (*(void**)(self + 0x114) == 0)
            AddPhysics__6CActorFv(self);
        *(Vec3*)(*(char**)(self + 0x114) + 0x1C) = v;
    }
}
}
