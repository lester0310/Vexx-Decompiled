// Vexx (GJXP51) - Span Area 1: fn_80170d80
// Address: 0x80170D80 - 0x801710F0 (size 0x370)
// Suggested PS2 name: CPlayerObject::PoleClimbAdvance (medium confidence)
// Build: needs -mps-float (frame 112) and .rodata 0x8027A2B4-0x8027A2CC owned
// by this unit (pool: 0, 0.01, 0.3, DEG2RAD, -0.3, PI).

#include "game/player.hpp"

extern "C" {
float fn_80196DEC(CPlayerObject*, void*);
extern float fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND;

static inline void DispatchVtbl(CPlayerObject* self, int code) {
    self->SetMode(code);
}

}

void CPlayerObject::PoleClimbAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->KeepOnPoleWhileClimbingIt(dt) == 0) {
        if (self->m_movingHand == 0) {
            DispatchVtbl(self, 77);
        } else {
            DispatchVtbl(self, 78);
        }
        return;
    }

    CActorMode* r9 = self->m_mode.Get();
    float f13 = r9 ? *(float*)((char*)reinterpret_cast<char*>(r9) + 16) : 0.0f;
    if (f13 < 0.01f) {
        return;
    }

    if (reinterpret_cast<char&>(self->m_pole->m_isActive) == 0) {
        DispatchVtbl(self, 1);
        return;
    }

    float rate = self->m_stickX;
    float arate = rate;
    if (rate < 0.0f) {
        arate = -rate;
    }

    if (arate > 0.3f) {
        self->TurnPlayerByRadians(rate * (fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND * 0.017453292f) * dt);

        vector3 v8 = self->PositionBetweenHandsOnPole();
        vector3 v9 = v8;
        const vector3& p = self->m_position;
        float px = p.x, py = p.y, pz = p.z;
        v9.x -= px;
        v9.y -= py;
        v9.z -= pz;

        if (self->Move(v9, 0, 0) == 0) {
            if (self->m_pole == 0) {
                return;
            }
            radian3 rot;
            self->GetRotations(&rot);
            rot.y = fn_80196DEC(self, self->m_pole);
            self->SetRotations(rot);
            vector3 pos = self->PositionBetweenHandsOnPole();
            self->SetPosition(pos);
        }

        self->m_poleYaw = self->ComputeRelativeToPoleYaw(self->m_pole);
    }

    if (self->m_stickY < -0.3f) {
        vector3 target = (&self->unknown2712[0])[self->m_movingHand];
        vector3 current = self->m_position;

        self->MoveActiveHandPoleClimbing(dt);

        vector3 v29 = self->PositionBetweenHandsOnPole();
        v29 -= self->m_position;

        if (self->Move(v29, 0, 0) == 0) {
            if (self->m_pole == 0) {
                return;
            }
            (&self->unknown2712[0])[self->m_movingHand] = target;
            self->SetPosition(current);
        }

        if (self->m_groundHits != 0) {
            self->TurnPlayerByRadians(3.1415927f);
            DispatchVtbl(self, 1);
        }
    } else {
        if (self->m_movingHand == 0) {
            DispatchVtbl(self, 77);
        } else {
            DispatchVtbl(self, 78);
        }
    }

    self->TestForGoingToPoleSit();
}
