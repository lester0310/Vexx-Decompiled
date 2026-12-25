struct Vec3 {
    float x, y, z;
    inline void Zero(float f) {
        z = f;
        y = f;
        x = f;
    }
};

extern "C" {
extern float lbl_8027A728;

void AddPhysics__6CActorFv(void* actor);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(void* actor, int setting);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_ModAngle2__Ff(float angle);
void SetCollides__6CActorFi(void* actor, int collides);
void SetGravityEffect__6CActorf(void* actor, float gravity);

void LiftActor__13CPlayerObjectFP6CActor(char* self, char* other) {
    *(char**)(self + 0xD30) = other;
    *(unsigned int*)(self + 0x44) |= 0x01000000;

    if (*(void**)(other + 0x114) == 0)
        AddPhysics__6CActorFv(other);
    ((Vec3*)(*(char**)(other + 0x114) + 0x1C))->Zero(lbl_8027A728);

    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(*(void**)(self + 0xD30), 0x8000);

    char* target = *(char**)(self + 0xD30);
    Vec3 angles;
    if (*(int*)(target + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, target + 0xF8);
    } else {
        const Vec3* src = (const Vec3*)(target + 0x108);
        int x = *(const int*)&src->x;
        int y = *(const int*)&src->y;
        int z = *(const int*)&src->z;
        *(int*)&angles.x = x;
        *(int*)&angles.y = y;
        *(int*)&angles.z = z;
    }
    *(float*)(self + 0xD50) = x_ModAngle2__Ff(angles.y);

    SetCollides__6CActorFi(*(void**)(self + 0xD30), 0);
    float grav = lbl_8027A728;
    *(unsigned int*)(*(char**)(self + 0xD30) + 0x44) |= 0x2000;
    SetGravityEffect__6CActorf(*(void**)(self + 0xD30), grav);

    typedef void (*VFn4)(void*, int, void*, void*);
    {
        char* vt = *(char**)(self + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(self + *(short*)(vt + 0x68), 34, 0, *(void**)(self + 0xD30));
    }
    {
        char* t = *(char**)(self + 0xD30);
        char* vt = *(char**)(t + 0x260);
        ((VFn4)*(void**)(vt + 0x6C))(t + *(short*)(vt + 0x68), 33, 0, self);
    }

    *(int*)(self + 0xD2C) = 1;
    ((Vec3*)(self + 0xD44))->Zero(lbl_8027A728);

    typedef void (*VFn)(void*, int);
    char* vt = *(char**)(self + 0x260);
    ((VFn)*(void**)(vt + 0x264))(self + *(short*)(vt + 0x260), 7);
}
}
