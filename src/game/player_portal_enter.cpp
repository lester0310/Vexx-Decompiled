// player_portal_enter (HandleKnocked__13CPlayerObjectFv)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C014;
extern const float lbl_8027C018;
float x_sqrt__Ff(float);
float x_atan2__Fff(float, float);

}

void CPlayerObject::HandleKnocked() {
    CBasicPhysics* physics = m_physics;
    vector3 forward = physics ? physics->m_velocity : CActor::m_ZeroVector;
    forward.y = lbl_8027C014;
    if (forward.Length() == lbl_8027C014) forward.z = lbl_8027C018;

    radian3 angles = m_rotation.Angles();
    vector3* f = &forward;
    angles.y = x_atan2__Fff(forward.x, f->z);
    SetRotations(angles);
    SetMode(102);
}
