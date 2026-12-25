struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027A30C;
extern float lbl_8027A310;

void CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(void* self);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
float x_ModAngle2__Ff(float angle);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3* rot);
float x_sqrt__Ff(float x);
void WorldDirection__6CActorCFRC7vector3(Vec3* out, const void* self, const Vec3* dir);
void AddPhysics__6CActorFv(void* self);

static inline const Vec3* GetVel(const char* self) {
    const char* phys = *(const char* const*)(self + 0x114);
    return (phys != 0) ? (const Vec3*)(phys + 0x1C) : &m_ZeroVector__6CActor;
}

static inline void applyTurn(char* self, float turnStep) {
    float maxTurn = turnStep;
    if (*(float*)(self + 1436) != lbl_8027A310) {
        Vec3 rot;

        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 248);
        } else {
            const int* src = (const int*)(self + 264);
            *(int*)&rot.x = *(int*)(self + 264);
            *(int*)&rot.y = src[1];
            *(int*)&rot.z = src[2];
        }
        float yaw = rot.y;
        float diff = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = diff;
        if (maxTurn != lbl_8027A310) {
            float absDiff = (diff < lbl_8027A310) ? -diff : diff;
            if (absDiff > maxTurn) {
                if (diff < lbl_8027A310) {
                    turnStep = -maxTurn;
                }
                absDiff = diff - turnStep;
                *(float*)(self + 1436) = absDiff;
                yaw += turnStep;
            } else {
                yaw += diff;
                *(float*)(self + 1436) = lbl_8027A310;
            }
        } else {
            yaw += diff;
        }
        rot.y = yaw;
        SetRotations__6CActorFRC7radian3(self, &rot);
    }
}

void WallJumpFallAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    CalculateDesiredChangeInYawScreenRelative__13CPlayerObjectFv(self);
    applyTurn(self, (*(float*)(self + 0x2E0) * lbl_8027A30C) * dt);
    Vec3 vel, out, dir;
    if (*(float*)(self + 0xB08) == lbl_8027A310) {
        const Vec3* src = GetVel(self);
        Vec3* v = &vel;
        vel = *src;
        float zero = lbl_8027A310;
        vel.y = zero;
        float spd = x_sqrt__Ff(v->x * v->x + v->y * v->y + v->z * v->z);

        Vec3* p = &dir;
        p->x = zero;
        float neg = -spd;
        p->y = zero;
        dir.z = neg;
        WorldDirection__6CActorCFRC7vector3(&out, self, p);

        *v = out;
        if (*(void**)(self + 0x114) == 0)
            AddPhysics__6CActorFv(self);
        *(float*)(*(char**)(self + 0x114) + 0x1C) = v->x;

        if (*(void**)(self + 0x114) == 0)
            AddPhysics__6CActorFv(self);
        *(float*)(*(char**)(self + 0x114) + 0x24) = vel.z;
    }
}
}
