

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C28C;
extern const float lbl_802A7AD8;

void OrientPlayerOnCliff(void*);

}

static inline void MoveTo(CPlayerObject* self, vector3 position) { self->MovePlayerWhileShimmyingOrClimbing(position, lbl_802A7AD8); }

void CPlayerObject::ClimbIdleAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->CheckForDropFromWall()) return;

    vector3 input;
    vector3* p = &input;
    float zero = 0.0f;
    input.x = zero;
    p->y = zero;
    p->z = zero;
    CPlayerClimb* part = &self->m_climb;
    if (part->DoClimbingLeap() == 1) return;
    CActorMode* mode = self->m_mode.Get();
    float time, tmp;
    if (mode) {
        tmp = mode->m_time;
        time = tmp;
    } else {
        time = zero;
    }
    tmp = lbl_8027C28C;
    if (time < tmp) return;

    vector3 dir;
    if (self->m_movingHand == 2) {
        dir = input;
        float z = 0.0f;
        int state;
        if (dir.x == z) {
            if (self->unknown2552) {
                state = 0;
                self->m_movingHand = state;
                goto done;
            } else if (dir.y > z) {
                goto positive;
            } else {
                state = self->unknown2548;
                self->m_movingHand = state;
                goto done;
            }
        } else if (dir.y == z) {
            state = 0;
            if (!(dir.x < z)) state = 1;
            self->m_movingHand = state;
            goto done;
        } else if (dir.y < z) {
            state = self->unknown2548;
            self->m_movingHand = state;
            goto done;
        } else {
        positive:
            state = self->unknown2544;
        }
        self->m_movingHand = state;
    done:
        ;
    }

    part->SetClimbingMode();
    MoveTo(self, self->GetPositionBetweenClimbers());
    OrientPlayerOnCliff(self);
}
