struct Vec3 {
    float x, y, z;
};

struct Quat {
    float x, y, z, w;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern float lbl_8027A640;

void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* rot, const Quat* quat);
float x_ModAngle2__Ff(float angle);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3& rot);
float x_sqrt__Ff(float x);
void WorldDirection__6CActorCFRC7vector3(Vec3*, const void* self, const Vec3& dir);
void AddPhysics__6CActorFv(void* self);

static inline const Vec3* GetVel(const char* self) {
    const char* phys = *(const char* const*)(self + 276);
    return (phys != 0) ? (const Vec3*)(phys + 28) : &m_ZeroVector__6CActor;
}

static inline void applyTurn(char* self, float turnStep) {
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != lbl_8027A640) {
        Vec3 rot;
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const Quat*)(self + 248));
        } else {
            const int* src = (const int*)(self + 264);
            *(int*)&rot.x = *(int*)(self + 264);
            *(int*)&rot.y = src[1];
            *(int*)&rot.z = src[2];
        }
        float yaw = rot.y;
        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (maxTurn != lbl_8027A640) {
            float absDiff = (diff < lbl_8027A640) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A640) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A640;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, rot);
    }
}

void fn_8017A108(char* self, float dt) {
    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    applyTurn(self, dt);

    Vec3 rot;
    Vec3 wdir;
    Vec3 dir;
    const Vec3* svel = GetVel(self);
    Vec3* r = &rot;
    Vec3* world = &wdir;
    rot = *svel;
    float zero = lbl_8027A640;
    rot.y = zero;
    float spd = x_sqrt__Ff(rot.x * rot.x + r->y * r->y + r->z * r->z);

    Vec3* d = &dir;
    dir.x = zero;
    float neg = -spd;
    d->y = zero;
    dir.z = neg;

    WorldDirection__6CActorCFRC7vector3(world, self, *d);

    *r = *world;
    if (*(char**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    *(float*)(*(char**)(self + 276) + 28) = rot.x;

    if (*(char**)(self + 276) == 0) {
        AddPhysics__6CActorFv(self);
    }
    *(float*)(*(char**)(self + 276) + 36) = rot.z;
}
}
