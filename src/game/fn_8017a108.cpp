struct Vec3 {
    float x, y, z;
};

struct Quat {
    float x, y, z, w;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027A640;

void fn_8016A638(void* self);
void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* rot, const Quat* quat);
float x_ModAngle2__Ff(float angle);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3& rot);
float x_sqrt__Ff(float x);
Vec3 WorldDirection__6CActorCFRC7vector3(const void* self, const Vec3& dir);
void AddPhysics__6CActorFv(void* self);

static inline const Vec3* GetVel(const char* self) {
    const char* phys = *(const char* const*)(self + 276);
    return (phys != 0) ? (const Vec3*)(phys + 28) : &m_ZeroVector__6CActor;
}

void fn_8017A108(char* self, float dt) {
    Vec3 rot;
    Vec3 wdir;
    Vec3 dir;
    char pad[36];

    float f29 = dt;
    fn_8016A638(self);

    if (*(float*)(self + 1436) != lbl_8027A640) {
        if (*(int*)(self + 244) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, (const Quat*)(self + 248));
        } else {
            rot = *(Vec3*)(self + 264);
        }

        float f1 = x_ModAngle2__Ff(*(float*)(self + 1436));
        *(float*)(self + 1436) = f1;
        float y = rot.y;

        if (dt != lbl_8027A640) {
            float f0 = f1;
            bool neg = (f1 < lbl_8027A640);
            if (neg) f0 = -f1;
            if (f0 <= dt) {
                y += f1;
                *(float*)(self + 1436) = lbl_8027A640;
            } else {
                if (neg) {
                    f29 = -dt;
                    *(float*)(self + 1436) = f1 - f29;
                    y += f29;
                } else {
                    *(float*)(self + 1436) = f1 - dt;
                    y += dt;
                }
            }
        }
        rot.y = y;
        SetRotations__6CActorFRC7radian3(self, rot);
    }

    const Vec3* svel = GetVel(self);
    rot = *svel;
    rot.y = lbl_8027A640;
    float spd = x_sqrt__Ff(rot.x * rot.x + rot.y * rot.y + rot.z * rot.z);

    dir.x = lbl_8027A640;
    dir.y = lbl_8027A640;
    dir.z = -spd;

    wdir = WorldDirection__6CActorCFRC7vector3(self, dir);

    rot = wdir;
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