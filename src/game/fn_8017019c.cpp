

#include "game/player.hpp"

extern "C" {
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
extern const float lbl_8027A25C; // 0.5f
extern const float lbl_8027A260; // 0.25f
extern float lbl_8027A264;       // 0.0f
extern const float lbl_8027A268; // 0.0174533f (deg2rad)

const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float& a, const float& b);
void AddFloatingPhysics__6CActor(void* self);
void UseUnderwaterSwimCam__13CJinxedCameraFi(void* cam, int enable);

}

void CPlayerObject::WaterBurstLeapSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    radian3 rot;
    vector3 velCopy; // 24(r1)
    struct { float a, b, pad[2]; } args;

    args.a = self->SwimForceScale();
    args.b = lbl_8027A25C;
    float mult = max__H1Zf_5x_stdRCX01T1_RCX01(args.a, args.b);

    if (self->m_physics == 0)
        self->AddPhysics();
    self->m_physics->m_velocity.y = self->m_parameters.fWaterBurstLeapInitialYVelocity * mult;
    float& lockout = self->m_airControlLockoutTime;
    lockout = lbl_8027A260;

    float zero = lbl_8027A264;
    self->m_airControl = zero;
    self->m_touchFrame = self->m_level->m_frame;

    CFloatingPhysics* fp = self->m_floatingPhysics.Get();
    self->unknown2240 = fp->m_area;
    if (fp == 0)
        AddFloatingPhysics__6CActor(self);
    self->m_floatingPhysics.Get()->m_area = zero;

    if (self->m_rotation.m_isQuaternion != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&rot, self->m_rotation.m_quaternion);
    } else {
        const int* src = reinterpret_cast<const int*>(&self->m_rotation.m_angles);
        *(int*)&rot.x = src[0];
        *(int*)&rot.y = src[1];
        *(int*)&rot.z = src[2];
    }

    int steep = (rot.x > self->m_parameters.fBurstLeapNoHorzVelocityPitch * lbl_8027A268);
    if (steep != 0) {
        CBasicPhysics* phys = self->m_physics;
        const vector3* vel = (phys != 0) ? &phys->m_velocity : &CActor::m_ZeroVector;
        velCopy = *vel;
        float z2 = lbl_8027A264;
        velCopy.x = z2;
        velCopy.z = z2;
        if (self->m_physics == 0)
            self->AddPhysics();
        int x = ((int*)&velCopy)[0];
        int y = ((int*)&velCopy)[1];
        int z = ((int*)&velCopy)[2];
        int* dst = (int*)&self->m_physics->m_velocity;
        dst[0] = x;
        dst[1] = y;
        dst[2] = z;
    }

    self->ExitWater();
    CJinxedCamera* cam = self->GetJinxedCamera();
    if (cam != 0)
        UseUnderwaterSwimCam__13CJinxedCameraFi(cam, 0);
}
