struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const float lbl_8027A19C;
extern const float lbl_8026D6B8;
extern const Vec3 m_ZeroVector__6CActor;

void AddPhysics__6CActorFv(void* self);
void Fall__13CPlayerObjectFi(void* self, int flag);

static inline float GetModeTime(const char* self) {
    const char* mode = *(const char* const*)(self + 0x144);
    if (mode != 0)
        return *(const float*)(mode + 0x10);
    return lbl_8027A19C;
}

static inline Vec3* EnsurePhysicsVel(char* self) {
    if (*(void**)(self + 0x114) == 0)
        AddPhysics__6CActorFv(self);
    return (Vec3*)(*(char**)(self + 0x114) + 0x1C);
}

void GroundBlastAdvance__13CPlayerObjectFR6CActorf(char* self, float dt) {
    if (GetModeTime(self) < *(float*)(self + 0x368)) {
        float xzDamp = *(float*)(self + 0x36C);
        float yDamp = *(float*)(self + 0x370);
        int steps = (int)(dt / lbl_8026D6B8);
        for (int i = 0; i < steps; i++) {
            xzDamp *= xzDamp;
            yDamp *= yDamp;
        }

        const char* phys = *(const char* const*)(self + 0x114);
        const Vec3* vel = (phys != 0) ? (const Vec3*)(phys + 0x1C) : &m_ZeroVector__6CActor;
        float newY = vel->y;
        newY *= yDamp;

        EnsurePhysicsVel(self)->y = lbl_8027A19C;

        Vec3* v = EnsurePhysicsVel(self);
        v->x *= xzDamp;
        v->y *= xzDamp;
        v->z *= xzDamp;

        EnsurePhysicsVel(self)->y = newY;
    }

    if (*(int*)(self + 0xA34) != 0) {
        Fall__13CPlayerObjectFi(self, 1);
    }
}
}
