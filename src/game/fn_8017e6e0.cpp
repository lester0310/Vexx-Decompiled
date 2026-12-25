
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

static inline float rotationY(char* self) {
    Vec3 angles;
    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, self + 0xF8);
    } else {
        const int* src = (const int*)(self + 0x108);
        *(int*)&angles.x = *(int*)(self + 0x108);
        *(int*)&angles.y = src[1];
        *(int*)&angles.z = src[2];
    }

    return angles.y;
}

void DropCarriedActor__13CPlayerObjectFv(char* self) {
    Vec3 rot;
    float zero = lbl_8027A740;
    rot.x = zero;
    Vec3* r = &rot;
    r->y = zero;
    r->z = zero;

    rot.y = rotationY(self);

    Vec3 position;
    Vec3 dir;
    const Vec3* myPos = (const Vec3*)(self + 0x48);
    SetRotations__6CActorFRC7radian3(*(void**)(self + 0xD30), &rot);

    void* carried = *(void**)(self + 0xD30);
    WorldDirection__6CActorCFRC7vector3(&dir, self, &lbl_8031E464);

    position.x = *(float*)(self + 0x48) + dir.x;
    position.y = myPos->y + dir.y;
    position.z = myPos->z + dir.z;
    SetPosition__6CActorFRC7vector3(carried, &position);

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

    *(void**)(self + 0xD30) = 0;
    *(void**)(self + 0xD2C) = 0;
    *(unsigned int*)(self + 0x44) &= ~0x01000000U;
}
}
