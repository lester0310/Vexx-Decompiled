struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027C2CC; // 0.0f
extern const float lbl_8027C2D0; // 0.5f
extern const float lbl_8027C2D4; // 0.01f

int CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(void* sub);
void fn_801EA1A4(void* sub, int idx, float val);
int JinxCanStandHere__13CPlayerObjectFv(void* self, float arg);
int Validate__12CShimmyProbeFv(void* sub);
void fn_801966B8(void* self);
void fn_80174920(void* self);
Vec3 ForwardInWorld__6CActorCFv(const void* self);
void AddPhysics__6CActorFv(void* self);

void LedgeShimmyCommonAdvance__13CPlayerObjectFR7vector3(char* self, const float* arg) {
    if (CheckHandsAreNotTooFarApartReleaseIfTheyAre__12CPlayerClimbFv(self + 0xF68) != 0)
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

    if (JinxCanStandHere__13CPlayerObjectFv(self, zero) == 0) {
        int ok = 1;
        if (Validate__12CShimmyProbeFv(sub) == 0) ok = 0;
        if (ok) {
            fn_801966B8(self);
            fn_80174920(self);
        }
        int ok2 = ok;
        if (ok2)
            return;
    }

    char* vt = *(char**)(self + 0x260);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 30);

    Vec3 v = ForwardInWorld__6CActorCFv(self);
    Vec3* pv = &v;
    v.x = -v.x * *(float*)(self + 0x434);
    v.y = *(float*)(self + 0x438);
    v.z = -v.z * *(float*)(self + 0x43C);

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    *(Vec3*)(*(char**)(self + 0x114) + 0x1C) = *pv;
}
}
