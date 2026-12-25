struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A25C; // 0.5f
extern const float lbl_8027A260; // 0.25f
extern float lbl_8027A264;       // 0.0f
extern const float lbl_8027A268; // 0.0174533f (deg2rad)
extern const Vec3 m_ZeroVector__6CActor;

float SwimForceScale__13CPlayerObjectFv(void* self);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
void AddPhysics__6CActorFv(void* self);
void AddFloatingPhysics__6CActor(void* self);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
void ExitWater__13CPlayerObjectFv(void* self);
void* GetJinxedCamera__13CPlayerObjectFv(void* self);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void* cam, int enable);

void WaterBurstLeapSetup__13CPlayerObjectFR6CActor(char* self) {
    Vec3 rot;     // 8(r1)
    Vec3 velCopy; // 24(r1)
    struct { float a, b, pad[2]; } args;


    args.a = SwimForceScale__13CPlayerObjectFv(self);
    args.b = lbl_8027A25C;
    float mult = max__H1Zf_5x_stdRCX01T1_RCX01(args.a, args.b);

    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    *(float*)(*(char**)(self + 0x114) + 0x20) = *(float*)(self + 0x3A4) * mult;
    *(float*)(self + 0xB00) = lbl_8027A260;

    float zero = lbl_8027A264;
    *(float*)(self + 0xAFC) = zero;
    *(int*)(self + 0xB04) = *(int*)(*(char**)(self + 0x58) + 0x188);

    char* fp = *(char**)(self + 0x118);
    *(float*)(self + 0x8C0) = *(float*)(fp + 4);
    if (fp == 0)
        AddFloatingPhysics__6CActor(self);
    *(float*)(*(char**)(self + 0x118) + 4) = zero;

    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
    } else {
        const int* src = (const int*)(self + 0x108);
        ((int*)&rot)[0] = src[0];
        ((int*)&rot)[1] = src[1];
        ((int*)&rot)[2] = src[2];
    }

    int steep = (rot.x > *(float*)(self + 0x3A8) * lbl_8027A268);
    if (steep != 0) {
        const char* phys = *(const char* const*)(self + 0x114);
        const Vec3* vel = (phys != 0) ? (const Vec3*)(phys + 0x1C) : &m_ZeroVector__6CActor;
        velCopy = *vel;
        float z2 = lbl_8027A264;
        velCopy.x = z2;
        velCopy.z = z2;
        if (*(void**)(self + 0x114) == 0)
            AddPhysics__6CActorFv(self);
        int x = ((int*)&velCopy)[0];
        int y = ((int*)&velCopy)[1];
        int z = ((int*)&velCopy)[2];
        int* dst = (int*)(*(char**)(self + 0x114) + 0x1C);
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }

    ExitWater__13CPlayerObjectFv(self);
    void* cam = GetJinxedCamera__13CPlayerObjectFv(self);
    if (cam != 0)
        UseUnderwaterSwimCam__13CJinxedCameraFi(cam, 0);
}
}
