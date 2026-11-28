// Vexx (GJXP51) - Span Area 1: fn_8017e50c
// Address: 0x8017E50C - 0x8017E6E0 (size 0x1D4)
// Symbol: fn_8017E50C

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

void fn_8017E50C(char* self) {
    radian3 angles;
    angles.x = lbl_8027A738;
    angles.y = lbl_8027A738;
    angles.z = lbl_8027A738;

    vector3 rotTemp;
    if (*(int*)(self + 0xF4) != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion((radian3*)&rotTemp, (const quaternion*)(self + 0xF8));
    } else {
        rotTemp = *(vector3*)(self + 0x108);
    }

    angles.y = rotTemp.y;
    void* heldActor = *(void**)(self + 0xD30);
    SetRotations__6CActorFRC7radian3(heldActor, angles);

    vector3 worldDir;
    WorldDirection__6CActorCFRC7vector3(&worldDir, self, lbl_8031E464);

    vector3 selfPos = *(vector3*)(self + 0x48);
    vector3 newPos;
    newPos.x = selfPos.x + worldDir.x;
    newPos.y = selfPos.y + worldDir.y;
    newPos.z = selfPos.z + worldDir.z;

    SetPosition__6CActorFRC7vector3(heldActor, newPos);

    if (*(void**)((char*)heldActor + 0x114) == 0) {
        AddPhysics__6CActorFv(heldActor);
    }

    char* phys = *(char**)((char*)heldActor + 0x114);
    vector3 velDir;
    WorldDirection__6CActorCFRC7vector3(&velDir, self, lbl_8031E470);

    *(vector3*)(phys + 0x1C) = velDir;
    SetCollides__6CActorFi(heldActor, 1);

    *(unsigned int*)((char*)heldActor + 0x44) &= ~0x00008000U;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(heldActor, 0x8000);
    SetGravityEffect__6CActorf(heldActor, lbl_8027A73C);

    typedef void (*VFunc)(char*, int, int, void*);
    char* vtable1 = *(char**)(self + 0x260);
    short off1 = *(short*)(vtable1 + 0x68);
    VFunc fn1 = *(VFunc*)(vtable1 + 0x6C);
    fn1(self + off1, 23, 0, heldActor);

    char* heldVtable = *(char**)((char*)heldActor + 0x260);
    short off2 = *(short*)(heldVtable + 0x68);
    VFunc fn2 = *(VFunc*)(heldVtable + 0x6C);
    fn2((char*)heldActor + off2, 24, 0, self);

    *(void**)(self + 0xD2C) = 0;
    *(void**)(self + 0xD30) = 0;
    *(unsigned int*)(self + 0x44) &= ~0x00800000U;
}
}
