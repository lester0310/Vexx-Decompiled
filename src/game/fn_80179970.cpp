

#include "game/player.hpp"

extern "C" {
float x_atan2__Fff(float x, float z);

}

void CPlayerObject::BeginPushing(const CCollision& arg1, CActor* arg2) {
    m_pushedActor = arg2;
    float yaw = x_atan2__Fff(arg1.m_contact.m_normal.x, arg1.m_contact.m_normal.z);
    SetRotations(0.0f, yaw, 0.0f);
    CalculateUnitForwardAlongGround(0, m_groundForward);

    CActor* other = m_pushedActor;
    if (other->m_physics == 0) {
        other->AddPhysics();
    }
    float zero = 0.0f;
    CBasicPhysics* p276 = other->m_physics;
    vector3* v1 = &p276->m_velocity;
    v1->z = zero;
    v1->y = zero;
    (&p276->m_velocity)->x = zero;

    CActor* other2 = m_pushedActor;
    vector3* v2 = &other2->m_movement;
    v2->z = zero;
    v2->y = zero;
    (&other2->m_movement)->x = zero;

    if (m_physics == 0) {
        AddPhysics();
    }
    CBasicPhysics* sp276 = m_physics;
    vector3* v3 = &sp276->m_velocity;
    v3->z = zero;
    v3->y = zero;
    (&sp276->m_velocity)->x = zero;

    SetMode(6);
}
