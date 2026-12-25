// Vexx (GJXP51) - Span Area 1: fn_8017e50c
// Address: 0x8017E50C - 0x8017E6E0 (size 0x1D4)
// Symbol: ThrowCarriedActor__13CPlayerObjectFv

struct vector3 {
    float x, y, z;
};

struct radian3 {
    float x, y, z;
};

struct quaternion {
    float x, y, z, w;
};

extern "C" {
extern const float lbl_8027A738; // 0.0f
extern const float lbl_8027A73C;
extern const vector3 lbl_8031E464;
extern const vector3 lbl_8031E470;

void BuildAngles__15CSchizoRotationFRC10quaternion(radian3* angles, const quaternion* rot);
void SetRotations__6CActorFRC7radian3(void* self, const radian3& rot);
void WorldDirection__6CActorCFRC7vector3(vector3* out, void* self, const vector3& dir);
void SetPosition__6CActorFRC7vector3(void* self, const vector3& pos);
void AddPhysics__6CActorFv(void* self);
void SetCollides__6CActorFi(void* self, int collides);
void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(void* self, int setting);
void SetGravityEffect__6CActorf(void* self, float gravity);

static inline void ReadAngles(vector3* out, const char* self) {
    BuildAngles__15CSchizoRotationFRC10quaternion((radian3*)out, (const quaternion*)(self + 0xF8));
}

void ThrowCarriedActor__13CPlayerObjectFv(char* self) {
    radian3 angles;
    radian3* a = &angles;
    angles.x = lbl_8027A738;
    a->y = lbl_8027A738;
    a->z = lbl_8027A738;

    vector3 rotTemp;
    if (*(int*)(self + 0xF4) != 0) {
        ReadAngles(&rotTemp, self);
    } else {
        const vector3* rot = (const vector3*)(self + 0x108);
        int x = *(int*)&rot->x;
        int y = *(int*)&rot->y;
        int z = *(int*)&rot->z;
        *(int*)&rotTemp.x = x;
        *(int*)&rotTemp.y = y;
        *(int*)&rotTemp.z = z;
    }

    angles.y = rotTemp.y;
    char** held = (char**)(self + 0xD30);
    SetRotations__6CActorFRC7radian3(*held, angles);
    vector3* temp = &rotTemp;
    const vector3* pos = (const vector3*)(self + 0x48);
    char* actor = *held;
    vector3 worldDir;
    WorldDirection__6CActorCFRC7vector3(&worldDir, self, lbl_8031E464);
    rotTemp.x = pos->x + worldDir.x;
    rotTemp.y = pos->y + worldDir.y;
    rotTemp.z = pos->z + worldDir.z;
    SetPosition__6CActorFRC7vector3(actor, *temp);

    char* target = *held;
    if (*(void**)(target + 0x114) == 0) {
        AddPhysics__6CActorFv(target);
    }
    char* phys = *(char**)(target + 0x114);
    vector3* vel = (vector3*)(phys + 0x1C);
    WorldDirection__6CActorCFRC7vector3(temp, self, lbl_8031E470);
    *vel = *temp;

    SetCollides__6CActorFi(*held, 1);

    *(unsigned int*)(*held + 0x44) &= ~0x00002000U;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(*held, 0x8000);
    SetGravityEffect__6CActorf(*held, lbl_8027A73C);

    typedef void (*VFunc)(char*, int, int, void*);
    char* vtable1 = *(char**)(self + 0x260);
    short off1 = *(short*)(vtable1 + 0x68);
    VFunc fn1 = *(VFunc*)(vtable1 + 0x6C);
    fn1(self + off1, 23, 0, *held);

    char* other = *held;
    char* heldVtable = *(char**)(other + 0x260);
    short off2 = *(short*)(heldVtable + 0x68);
    VFunc fn2 = *(VFunc*)(heldVtable + 0x6C);
    fn2(other + off2, 24, 0, self);

    *(void**)(self + 0xD30) = 0;
    *(void**)(self + 0xD2C) = 0;
    *(unsigned int*)(self + 0x44) &= ~0x01000000U;
}
}
