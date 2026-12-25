

#include "game/player.hpp"

extern "C" {
extern float lbl_8027C2E8; // 0.0f
extern const float lbl_8027C2EC; // 1.0f
extern const float lbl_8027C2F0; // 0.5f
extern const float lbl_8027C2F4; // pi
extern const float fPLAYER_CLIMB_DOWN_VELOCITY; // -3.7f

}

void CPlayerObject::ClimbDownAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 vel;
    float zero = lbl_8027C2E8;
    vector3* v = &vel;
    vel.x = zero;
    v->y = fPLAYER_CLIMB_DOWN_VELOCITY;
    v->z = zero;

    if (self->m_physics == 0)
        self->AddPhysics();
    self->m_physics->m_velocity = *v;
    self->m_cliffGrabDelay = lbl_8027C2EC;

    if (self->CheckForDropFromWall() == 0) {
        if (self->m_stickY < lbl_8027C2F0) {
            self->m_cliffGrabDelay = zero;
            if (self->AttemptCliffGrab() == 0) {
                self->unknown644 = zero;
                self->Fall(1);
            }
        }

        if (self->LeapFindAndHugWall() == 0) {
            self->unknown644 = lbl_8027C2E8;
            self->SetMode(30);
        }

        if (self->JinxCanStandHere(lbl_8027C2E8) != 0) {
            self->unknown644 = lbl_8027C2E8;
            self->m_oldParts |= 2;
            float pi = lbl_8027C2F4;
            self->m_rotation.EditAngles().y += pi;
            self->SetMode(1);
        }
    }
}
