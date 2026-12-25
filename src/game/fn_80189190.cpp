#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C30C;
extern const float lbl_8027C310;
extern const float lbl_8027C314;
extern const float lbl_802A7AD8[];

void OrientPlayerOnCliff(void* self);

}

static inline void MoveTo(CPlayerObject* self, vector3 position) { self->MovePlayerWhileShimmyingOrClimbing(position, lbl_802A7AD8[0]); }

void CPlayerObject::ClimbLeapCatchAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->Mesh()->GetAnimReachedEnd() != 0) {
        self->SetMode(0x2E);
        return;
    }

    if (self->CheckForDropFromWall() != 0)
        return;

    MoveTo(self, self->GetPositionBetweenClimbers());
    OrientPlayerOnCliff(self);

    CActorMode* physics = self->m_mode.Get();
    float physicsValue;
    if (physics != 0)
        physicsValue = physics->m_time;
    else
        physicsValue = lbl_8027C30C;

    if (physicsValue > lbl_8027C310) {
        float lateral = self->m_stickY;
        if (lateral < lbl_8027C314) {
            self->SetMode(0x2A);
            return;
        }
        if (lateral > lbl_8027C310) {
            self->SetMode(0x2B);
            return;
        }

        float vertical = self->m_stickX;
        if (vertical < lbl_8027C314) {
            self->SetMode(0x2C);
            return;
        }
        if (vertical > lbl_8027C310) {
            self->SetMode(0x2D);
            return;
        }
    }

    if (self->unknown14328[1] != 0)
        self->m_climb.DoClimbingLeap();
}
