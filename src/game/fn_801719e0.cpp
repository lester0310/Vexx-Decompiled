struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027A30C; // 0.0174533f
extern const float lbl_8027A310; // 0.0f

void fn_8016A638(void* self);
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

void fn_801719E0(char* self, float dt) {
    struct {
        Vec3 v8;   // 8(r1)
        int pad0;
        Vec3 v24;  // 24(r1)
        int pad1;
        Vec3 v40;  // 40(r1)
        int pad2[9];
    } loc;

    fn_8016A638(self);

    float maxTurn = (*(float*)(self + 0x2E0) * lbl_8027A30C) * dt;
    float step = maxTurn;

    if (*(float*)(self + 0x59C) != lbl_8027A310) {
        if (*(int*)(self + 0xF4) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&loc.v8, self + 0xF8);
        } else {
            loc.v8 = *(const Vec3*)(self + 0x108);
        }

        float y = loc.v8.y;
        float rem = x_ModAngle2__Ff(*(float*)(self + 0x59C));
        *(float*)(self + 0x59C) = rem;

        float zero = lbl_8027A310;
        if (maxTurn != zero) {
            float absRem = (rem < zero) ? -rem : rem;
            if (absRem > maxTurn) {
                if (rem < zero)
                    step = -maxTurn;
                *(float*)(self + 0x59C) = rem - step;
                y += step;
            } else {
                y += rem;
                *(float*)(self + 0x59C) = zero;
            }
        } else {
            y += rem;
        }

        loc.v8.y = y;
        SetRotations__6CActorFRC7radian3(self, &loc.v8);
    }

    if (*(float*)(self + 0xB08) == lbl_8027A310) {
        loc.v8 = *GetVel(self);
        float zero = lbl_8027A310;
        loc.v8.y = zero;
        float spd = x_sqrt__Ff(loc.v8.x * loc.v8.x + loc.v8.y * loc.v8.y + loc.v8.z * loc.v8.z);

        loc.v40.x = zero;
        loc.v40.y = zero;
        loc.v40.z = -spd;
        WorldDirection__6CActorCFRC7vector3(&loc.v24, self, &loc.v40);

        loc.v8 = loc.v24;
        if (*(void**)(self + 0x114) == 0)
            AddPhysics__6CActorFv(self);
        *(float*)(*(char**)(self + 0x114) + 0x1C) = loc.v8.x;

        if (*(void**)(self + 0x114) == 0)
            AddPhysics__6CActorFv(self);
        *(float*)(*(char**)(self + 0x114) + 0x24) = loc.v8.z;
    }
}
}