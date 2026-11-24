struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027A26C;

void BuildAngles__15CSchizoRotationFRC10quaternion(Vec3* out, const void* quat);
void SetRotations__6CActorFRC7radian3(void* self, const Vec3* rot);
float x_sqrt__Ff(float x);
float x_atan2__Fff(float y, float x);

static inline const Vec3* GetVelocity(const char* self) {
    const char* phys = *(const char* const*)(self + 0x114);
    if (phys != 0)
        return (const Vec3*)(phys + 0x1C);
    return &m_ZeroVector__6CActor;
}

void fn_80170358(char* self) {
    Vec3 rot;
    volatile char pad[4];
    if (GetVelocity(self)->y > lbl_8027A26C) {
        float ratio = GetVelocity(self)->y / *(float*)(self + 0xBC8);
        if (*(int*)(self + 0xF4) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
        } else {
            rot = *(const Vec3*)(self + 0x108);
        }
        rot.x = *(float*)(self + 0xBC4) * ratio;
        SetRotations__6CActorFRC7radian3(self, &rot);
    } else {
        if (*(int*)(self + 0xF4) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
        } else {
            rot = *(const Vec3*)(self + 0x108);
        }
        const Vec3* vel = GetVelocity(self);
        float horiz = x_sqrt__Ff(vel->z * vel->z + vel->x * vel->x);
        rot.x = x_atan2__Fff(vel->y, horiz);
        SetRotations__6CActorFRC7radian3(self, &rot);
    }
}
}
