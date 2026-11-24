
struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A740; // 0.0f
extern const float lbl_8027A744; // 1.0f
extern const Vec3 lbl_8031E464;

void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
void SetRotations__6CActorFRC7radian3(void* actor, const Vec3* rot);
void WorldDirection__6CActorCFRC7vector3(Vec3* out, const void* actor, const Vec3* in);
void SetPosition__6CActorFRC7vector3(void* actor, const Vec3* pos);
void SetCollides__6CActorFi(void* actor, int flag);
void SetGravityEffect__6CActorf(void* actor, float val);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int flag);

void fn_8017E6E0(char* self) {
    Vec3 rot; // 8(r1)
    Vec3 tmp; // 24(r1)
    Vec3 dir; // 40(r1)

    float zero = lbl_8027A740;
    rot.x = zero;
    rot.z = zero;
    rot.y = zero;

    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&tmp, self + 0xF8);
    } else {
        tmp = *(const Vec3*)(self + 0x108);
    }

    rot.y = tmp.y;
    const Vec3* myPos = (const Vec3*)(self + 0x48);
    SetRotations__6CActorFRC7radian3(*(void**)(self + 0xD30), &rot);

    void* carried = *(void**)(self + 0xD30);
    WorldDirection__6CActorCFRC7vector3(&dir, self, &lbl_8031E464);

    tmp.z = myPos->z + dir.z;
    tmp.x = myPos->x + dir.x;
    tmp.y = myPos->y + dir.y;
    SetPosition__6CActorFRC7vector3(carried, &tmp);

    SetCollides__6CActorFi(*(void**)(self + 0xD30), 1);
    SetGravityEffect__6CActorf(*(void**)(self + 0xD30), lbl_8027A744);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(*(void**)(self + 0xD30), 0x8000);

    typedef void (*VFn4)(void*, int, void*, void*);
    {
        char* vt = *(char**)(self + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(self + *(short*)(vt + 0x68), 23, 0, *(void**)(self + 0xD30));
    }
    {
        char* c = *(char**)(self + 0xD30);
        char* vt = *(char**)(c + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(c + *(short*)(vt + 0x68), 24, 0, self);
    }

    *(void**)(self + 0xD2C) = 0;
    *(void**)(self + 0xD30) = 0;
    *(unsigned int*)(self + 0x44) &= ~0x01000000U;
}
}
