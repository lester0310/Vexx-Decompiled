

#include "game/player.hpp"

extern "C" {
void BuildAngles__15CSchizoRotationFRC10quaternion(radian3*, const quaternion&);
extern const float lbl_8027A174; // 1.0f
extern const float lbl_8027A178; // 0.5f
extern const float lbl_8027A17C; // 0.0174533f
extern const float lbl_8026D6B8; // 0.0166667f
extern const float lbl_8027A180; // 0.05f
extern const float lbl_8027A184; // 57.2958f

void fn_80117474(radian3*, int, float, float, float);
float x_ModAngle2__Ff(float);
}

static inline radian3 RotationsOf(const CActor* actor) {
    if (actor->m_rotation.m_isQuaternion) return CSchizoRotation::BuildAngles(actor->m_rotation.m_quaternion);
    return actor->m_rotation.m_angles;
}
static inline int ModeOf(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_current : 0; }

void CPlayerObject::GlideAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float limit = self->m_parameters.fGlidingMaxPitch;
    float input = self->m_stickY;
    float negLimit = -limit;
    float target = (negLimit + (limit - negLimit) * ((input + lbl_8027A174) * lbl_8027A178)) * lbl_8027A17C;
    radian3 angles = RotationsOf(self);
    fn_80117474(&angles, (int)(elapsed / lbl_8026D6B8), angles.x, target, lbl_8027A180);
    angles.x = x_ModAngle2__Ff(angles.x);
    self->SetRotations(angles);

    self->CalculateGlidingVelocity(elapsed);
    self->CalculateGlidingTurning(elapsed);

    if (self->m_rotation.m_isQuaternion != 0) {
        BuildAngles__15CSchizoRotationFRC10quaternion(&angles, self->m_rotation.m_quaternion);
    } else {
        const int* src = reinterpret_cast<const int*>(&self->m_rotation.m_angles);
        *(int*)&angles.x = src[0];
        *(int*)&angles.y = src[1];
        *(int*)&angles.z = src[2];
    }
    float degrees = x_ModAngle2__Ff(angles.x) * lbl_8027A184;
    float halfLimit = self->m_parameters.fGlidingMaxPitch * lbl_8027A178;
    if (degrees < -halfLimit) {
        if (ModeOf(self) != 34) self->SetMode(34);
    } else if (degrees > halfLimit) {
        if (ModeOf(self) != 35) self->SetMode(35);
    } else {
        if (ModeOf(self) != 33) self->SetMode(33);
    }
    self->m_glidePitch = degrees;
}
