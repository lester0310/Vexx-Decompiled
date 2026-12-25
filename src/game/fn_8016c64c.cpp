struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027A0DC;
extern const float lbl_8027A0E0;

float ReduceVelocity__13CPlayerObjectFf(void* self);
float CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(void* self);
float CurrentRateOfDeceleration__13CPlayerObjectCFv(void* self);
void AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(void* self, float dt, float speed);
void AddPhysics__6CActorFv(void* actor);
void Fall__13CPlayerObjectFi(void* self, int arg);
void ForwardInWorld__6CActorCFv(Vec3*, const void* self);
Vec3 BackwardInWorld__6CActorCFv(const void* self);
void SetPosition__6CActorFRC7vector3(void* self, const Vec3& pos);

static inline const Vec3* GetVel(const char* actor) {
    const char* phys = *(const char* const*)(actor + 276);
    return (phys != 0) ? (const Vec3*)(phys + 28) : &m_ZeroVector__6CActor;
}

typedef void (*VFn)(void*, int);

void PushAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    float motion = ReduceVelocity__13CPlayerObjectFf(self);
    *(float*)(self + 2120) = CalculateDesiredHorizontalVelocityScale__13CPlayerObjectCFv(self);
    *(float*)(self + 2120) *= CurrentRateOfDeceleration__13CPlayerObjectCFv(self);
    AccelerateToDesiredHorizontalVelocity__13CPlayerObjectFff(self, dt, motion);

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
        Fall__13CPlayerObjectFi(self, 1);
        return;
    }

    Vec3 fwd;
    float scale = lbl_8027A0DC;
    if (!(*(float*)(self + 2120) < scale)) {
        ForwardInWorld__6CActorCFv(&fwd, self);
        Vec3* dir = &fwd;
        const Vec3* v1472 = (const Vec3*)(self + 1472);
        if (!(fwd.x * v1472->x + dir->y * v1472->y + dir->z * v1472->z < lbl_8027A0E0)) {
            return;
        }
    }

    Vec3 newPos, scaled;
    Vec3 bwd = BackwardInWorld__6CActorCFv(self);
    scaled.x = bwd.x * scale;
    scaled.y = bwd.y * scale;
    scaled.z = bwd.z * scale;
    const Vec3* mypos = (const Vec3*)(self + 72);
    newPos.x = mypos->x + scaled.x;
    newPos.y = mypos->y + scaled.y;
    newPos.z = mypos->z + scaled.z;
    SetPosition__6CActorFRC7vector3(self, newPos);

    char* vt = *(char**)(self + 608);
    ((VFn)*(void**)(vt + 612))(self + *(short*)(vt + 608), 1);
}
}
