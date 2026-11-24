struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_80282130;
extern const float lbl_80282134;
extern const float lbl_80282138;

float x_1oversqrt__Ff(float x);
int fn_801C9C04(void* self, Vec3* v, int a, int b, int c, void* out);
void* Player__6CLevelCFi(void* level, int index);
void fn_801D3518(void* sub, void* player);
void fn_801C9D88(void* self, Vec3* v, void* out);

static inline bool SafeNormalizeXZ(Vec3& v) {
    float sq = v.z * v.z + v.x * v.x;
    bool ok = (sq >= lbl_80282138);
    if (ok) {
        float inv = x_1oversqrt__Ff(sq);
        v.x *= inv;
        v.z *= inv;
    }
    return ok;
}

void fn_801B67FC(char* self) {
    Vec3 diff;
    diff.x = *(float*)(self + 72);
    diff.y = *(float*)(self + 76);
    diff.z = *(float*)(self + 80);

    float f31 = lbl_80282134;
    diff.x -= *(float*)(self + 196);
    diff.y = f31;
    diff.z -= *(float*)(self + 204);

    SafeNormalizeXZ(diff);

    char out[8];
    volatile char pad[8];

    if (fn_801C9C04(self, &diff, 1, 1, 0, out) != 0) {
        void* level = *(void**)(self + 88);
        void* player = Player__6CLevelCFi(level, 0);
        fn_801D3518(self + 1368, player);
        fn_801C9D88(self, &diff, out);

        typedef void (*VFn)(void*, int);
        char* vtbl = *(char**)(self + 0x260);
        short offset = *(short*)(vtbl + 0x260);
        VFn fn = *(VFn*)(vtbl + 0x264);
        fn(self + offset, 4);
        return;
    }

    char* pMode = *(char**)(self + 0x144);
    float time = (pMode != 0) ? *(float*)(pMode + 16) : f31;
    if (time > lbl_80282130) {
        typedef void (*VFn)(void*, int);
        char* vtbl = *(char**)(self + 0x260);
        short offset = *(short*)(vtbl + 0x260);
        VFn fn = *(VFn*)(vtbl + 0x264);
        fn(self + offset, 4);
    }
}
}
