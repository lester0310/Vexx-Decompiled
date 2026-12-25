

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A118;
extern const float lbl_8027A11C;

float x_ModAngle2__Ff(float);

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

static inline vector3 LookPosition(const CJinxedCamera* camera) { return camera->m_lookPosition; }

}

void CPlayerObject::FirstPersonWaterSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_physics == 0)
        self->AddPhysics();

    float zero = lbl_8027A118;
    Zero(*(&self->m_physics->m_velocity), zero);

    self->m_yawStep = zero;
    self->m_lookPitch = zero;

    self->m_lookYaw = self->m_rotation.Angles().y;
    self->m_bodyIsTurning = 0;
    self->m_firstPersonIsOff = 0;
    self->m_headLimits.m_min.x = x_ModAngle2__Ff(lbl_8027A11C);

    CJinxedCamera* camera = self->GetBlendedCamera();
    if (camera != 0) {
        self->m_lookTarget = camera->m_position;
        self->m_lookPosition = LookPosition(camera);
    }
}
