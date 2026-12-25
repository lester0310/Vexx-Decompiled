

#include "game/player.hpp"

extern "C" {
extern float lbl_8027A0E8;
extern const float lbl_8027A0EC;
extern float fPLAYER_MAX_STEP_HEIGHT;

float x_ModAngle2__Ff(float angle);

static inline vector3 LookPosition(const CJinxedCamera* camera) { return camera->m_lookPosition; }

}

void CPlayerObject::FirstPersonSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_physics == 0)
        self->AddPhysics();

    CBasicPhysics* phys = self->m_physics;
    float zero = lbl_8027A0E8;
    vector3* v = &phys->m_velocity;
    float a = fPLAYER_MAX_STEP_HEIGHT;
    v->z = zero;
    v->y = zero;
    v->x = zero;
    self->SetStepping(1, a, a);

    self->m_yawStep = zero;

    float yaw = self->m_rotation.Angles().y;
    self->m_lookPitch = lbl_8027A0E8;
    self->m_lookYaw = yaw;
    self->m_bodyIsTurning = 0;
    self->m_firstPersonIsOff = 0;
    self->m_firstPersonYaw = yaw;
    self->m_bones[0].m_min.x = x_ModAngle2__Ff(lbl_8027A0EC);

    CJinxedCamera* camera = self->GetBlendedCamera();
    if (camera != 0) {
        self->m_lookTarget = camera->m_position;
        self->m_lookPosition = LookPosition(camera);
    }
}
