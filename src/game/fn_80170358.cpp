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

void WaterNormalLeapAdvance__13CPlayerObjectFR6CActorf(char* self) {
    Vec3 rot;
    if (GetVelocity(self)->y > lbl_8027A26C) {
        float ratio = GetVelocity(self)->y / *(float*)(self + 0xBC8);
        if (*(int*)(self + 0xF4) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
        } else {
            { const int* s_ = (const int*)(self + 0x108);
            ((int*)&rot)[0] = s_[0]; ((int*)&rot)[1] = s_[1]; ((int*)&rot)[2] = s_[2]; }
        }
        rot.x = *(float*)(self + 0xBC4) * ratio;
        SetRotations__6CActorFRC7radian3(self, &rot);
    } else {
        if (*(int*)(self + 0xF4) != 0) {
            BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self + 0xF8);
        } else {
            { const int* s_ = (const int*)(self + 0x108);
            ((int*)&rot)[0] = s_[0]; ((int*)&rot)[1] = s_[1]; ((int*)&rot)[2] = s_[2]; }
        }
        const Vec3* vel = GetVelocity(self);
        float horiz = x_sqrt__Ff(vel->x * vel->x + vel->z * vel->z);
        rot.x = x_atan2__Fff(vel->y, horiz);
        SetRotations__6CActorFRC7radian3(self, &rot);
    }
}
}
