struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027A0DC;
extern const float lbl_8027A0E0;

float fn_8016A064(void* self);
float fn_8016B604(void* self);
float fn_8017F8D8(void* self);
void fn_80169CA0(void* self, float dt);
void AddPhysics__6CActorFv(void* actor);
void fn_8017A820(void* self, int arg);
Vec3 ForwardInWorld__6CActorCFv(const void* self);
Vec3 BackwardInWorld__6CActorCFv(const void* self);
void SetPosition__6CActorFRC7vector3(void* self, const Vec3& pos);

static inline const Vec3* GetVel(const char* actor) {
    const char* phys = *(const char* const*)(actor + 276);
    return (phys != 0) ? (const Vec3*)(phys + 28) : &m_ZeroVector__6CActor;
}

typedef void (*VFn)(void*, int);

void fn_8016C64C(char* self, float dt) {
    Vec3 fwd;
    Vec3 newPos;
    Vec3 scaled;
    Vec3 bwd;
    char pad[20];

    float f31 = fn_8016A064(self);
    *(float*)(self + 2120) = fn_8016B604(self);
    *(float*)(self + 2120) *= fn_8017F8D8(self);
    fn_80169CA0(self, dt);

    char* target = *(char**)(self + 2752);
    const Vec3* tvel = GetVel(target);
    float ty = tvel->y;

    const Vec3* svel = GetVel(self);
    char* target2 = *(char**)(self + 2752);
    if (*(char**)(target2 + 276) == 0) {
        AddPhysics__6CActorFv(target2);
    }
    *(Vec3*)(*(char**)(target2 + 276) + 28) = *svel;

    char* target3 = *(char**)(self + 2752);
    if (*(char**)(target3 + 276) == 0) {
        AddPhysics__6CActorFv(target3);
    }
    *(float*)(*(char**)(target3 + 276) + 32) = ty;

    if (*(int*)(self + 2124) == 0) {
        fn_8017A820(self, 1);
        return;
    }

    if (*(float*)(self + 2120) >= lbl_8027A0DC) {
        fwd = ForwardInWorld__6CActorCFv(self);
        const Vec3* v1472 = (const Vec3*)(self + 1472);
        if (fwd.x * v1472->x + fwd.y * v1472->y + fwd.z * v1472->z >= lbl_8027A0E0) {
            return;
        }
    }

    bwd = BackwardInWorld__6CActorCFv(self);
    scaled.x = bwd.x * f31;
    scaled.y = bwd.y * f31;
    scaled.z = bwd.z * f31;
    const Vec3* mypos = (const Vec3*)(self + 72);
    newPos.x = mypos->x + scaled.x;
    newPos.y = mypos->y + scaled.y;
    newPos.z = mypos->z + scaled.z;
    SetPosition__6CActorFRC7vector3(self, newPos);

    char* vt = *(char**)(self + 608);
    ((VFn)*(void**)(vt + 612))(self + *(short*)(vt + 608), 1);
}
}