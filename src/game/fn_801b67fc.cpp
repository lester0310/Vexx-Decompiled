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
void HandleCliffAhead__9CCreatureFRC7vector3RC7vector3(void* self, Vec3* v, void* out);

void AdvanceFlankMode__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFf(char* self) {
    const float* zero = &lbl_80282134;
    const float* epsilon = &lbl_80282138;
    Vec3 diff = *(const Vec3*)(self + 72);
    Vec3* d = &diff;
    char out[16];
    float zeroValue = *zero;
    diff.x -= *(float*)(self + 196);
    d->y = zeroValue;
    d->z -= *(float*)(self + 204);

    float sq = diff.x * diff.x + d->z * d->z;
    bool ok = (sq >= *epsilon);
    if (ok) {
        float inv = x_1oversqrt__Ff(sq);
        diff.x *= inv;
        d->z *= inv;
    }
    if (fn_801C9C04(self, &diff, 1, 1, 0, out) != 0) {
        void* level = *(void**)(self + 88);
        void* sub = self + 1368;
        void* player = Player__6CLevelCFi(level, 0);
        fn_801D3518(sub, player);
        HandleCliffAhead__9CCreatureFRC7vector3RC7vector3(self, &diff, out);

        typedef void (*VFn)(void*, int);
        char* vtbl = *(char**)(self + 0x260);
        short offset = *(short*)(vtbl + 0x260);
        VFn fn = *(VFn*)(vtbl + 0x264);
        fn(self + offset, 4);
        return;
    }

    char* pMode = *(char**)(self + 0x144);
    float time, tmp;
    if (pMode) {
        tmp = *(float*)(pMode + 16);
        time = tmp;
    } else {
        time = zeroValue;
    }
    tmp = lbl_80282130;
    if (time > tmp) {
        typedef void (*VFn)(void*, int);
        char* vtbl = *(char**)(self + 0x260);
        short offset = *(short*)(vtbl + 0x260);
        VFn fn = *(VFn*)(vtbl + 0x264);
        fn(self + offset, 4);
    }
}
}
