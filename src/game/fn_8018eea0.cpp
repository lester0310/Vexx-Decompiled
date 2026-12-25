

#include "game/player.hpp"

extern "C" {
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

static inline const vector3* GetVelocity(const CPlayerObject* self) {
    const char* phys = *(const char* const*)(&self->m_physics);
    return (phys != 0) ? (const vector3*)(phys + 0x1C) : &CActor::m_ZeroVector;
}

}

void CPlayerObject::UpdateLeaning(float) {
    if (unknown14408 != 0) {
        if (unknown14404 != 0) {
            fn_800D62F0(this, 1);
        } else {
            fn_800D6328(this, 1);
        }
        fn_800D6328(this, 0);
    } else {
        fn_800D62F0(this, 1);
        fn_800D62F0(this, 0);
    }

    float tilt;
    if (unknown2124 != 0) {
        const vector3* vel = GetVelocity(this);
        float a1 = x_atan2__Fff(vel->x, vel->z);
        vector3* prev = &unknown14444;
        float a2 = x_atan2__Fff(prev->x, prev->z);
        float diff = x_MinAngleDiff__Fff(a1, a2);
        tilt = (diff * lbl_8027C4B0) * lbl_8027C4AC;

        const vector3* vel2 = GetVelocity(this);
        float speed = x_sqrt__Ff(vel2->x * vel2->x + vel2->y * vel2->y + vel2->z * vel2->z);
        tilt *= speed;
    } else {
        tilt = lbl_8027C4B4;
    }

    if (tilt > lbl_8027C4A8)
        tilt = lbl_8027C4A8;
    if (tilt < lbl_8027C4B8)
        tilt = lbl_8027C4B8;

    float d = x_MinAngleDiff__Fff(tilt * lbl_8027C4BC, unknown14440);
    unknown14440 += d * lbl_8027C4C0;

    unknown14444 = *GetVelocity(this);
}
