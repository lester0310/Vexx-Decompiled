struct Vec3 {
    float x, y, z;
};

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const float lbl_8027C4A8; // 20.0f
extern const float lbl_8027C4AC; // 0.5f
extern const float lbl_8027C4B0; // 57.2958f (rad2deg)
extern const float lbl_8027C4B4; // 0.0f
extern const float lbl_8027C4B8; // -20.0f
extern const float lbl_8027C4BC; // 0.0174533f (deg2rad)
extern const float lbl_8027C4C0; // 0.13f

void fn_800D62F0(void* self, int arg);
void fn_800D6328(void* self, int arg);
float x_atan2__Fff(float y, float x);
float x_MinAngleDiff__Fff(float a, float b);
float x_sqrt__Ff(float x);

static inline const Vec3* GetVelocity(const char* self) {
    const char* phys = *(const char* const*)(self + 0x114);
    return (phys != 0) ? (const Vec3*)(phys + 0x1C) : &m_ZeroVector__6CActor;
}

void fn_8018EEA0(char* self) {
    volatile char pad[8];

    if (*(int*)(self + 0x3848) != 0) {
        if (*(int*)(self + 0x3844) != 0) {
            fn_800D62F0(self, 1);
        } else {
            fn_800D6328(self, 1);
        }
        fn_800D6328(self, 0);
    } else {
        fn_800D62F0(self, 1);
        fn_800D62F0(self, 0);
    }

    float tilt;
    if (*(int*)(self + 0x84C) != 0) {
        const Vec3* vel = GetVelocity(self);
        float a1 = x_atan2__Fff(vel->x, vel->z);
        Vec3* prev = (Vec3*)(self + 0x386C);
        float a2 = x_atan2__Fff(prev->x, prev->z);
        float diff = x_MinAngleDiff__Fff(a1, a2);
        tilt = (diff * lbl_8027C4B0) * lbl_8027C4AC;

        const Vec3* vel2 = GetVelocity(self);
        float speed = x_sqrt__Ff(vel2->x * vel2->x + vel2->y * vel2->y + vel2->z * vel2->z);
        tilt *= speed;
    } else {
        tilt = lbl_8027C4B4;
    }

    if (tilt > lbl_8027C4A8)
        tilt = lbl_8027C4A8;
    if (tilt < lbl_8027C4B8)
        tilt = lbl_8027C4B8;

    float d = x_MinAngleDiff__Fff(tilt * lbl_8027C4BC, *(float*)(self + 0x3868));
    *(float*)(self + 0x3868) += d * lbl_8027C4C0;

    *(Vec3*)(self + 0x386C) = *GetVelocity(self);
}
}
