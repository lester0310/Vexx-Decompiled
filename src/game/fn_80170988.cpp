// Vexx (GJXP51) - 0x80170988 - 0x80170D80 (size 0x3F8)
// CPlayerObject::PoleDownAdvance(CActor&, float) by PS2 name match (medium)
//
// Built with -mps-float. Owns .rodata 0x8027A294-0x8027A2B4, so those constants
// must stay literals.

#include "game/player.hpp"

extern "C" float x_sqrt__Ff(float);

extern "C" {
extern float fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND; // degrees per second

float fn_80196DEC(CPlayerObject*, CActor*);

static inline float Abs(float v) { return v < 0.0f ? -v : v; }

static inline float Speed(const CPlayerObject* player) { return player->m_mode.Get() ? player->m_mode->m_time : 0.0f; }

static inline const vector3& PositionOf(const CPlayerObject* player) { return player->m_position; }

static inline vector3& SetLength(vector3& v, float target) {
    float length = v.Length();
    float scale = length > 0.0f ? target / length : 0.0f;
    return v *= scale;
}

}

void CPlayerObject::PoleDownAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->KeepOnPoleWhileClimbingIt(elapsed);
    if (Speed(self) < 0.01f) {
        return;
    }
    if (!self->m_pole->m_isActive) {
        self->SetMode(1);
        return;
    }
    float startY = PositionOf(self).y;
    if (Abs(self->m_stickX) > 0.3f) {
        self->TurnPlayerByRadians(self->m_stickX * (fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND * 0.017453292f) * elapsed);
        vector3 grip = self->PositionBetweenHandsOnPole();
        vector3 move = grip;
        move -= PositionOf(self);
        if (!self->Move(move, 0, 0)) {
            if (self->m_pole == 0) {
                return;
            }
            radian3 rotations;
            self->GetRotations(&rotations);
            rotations.y = fn_80196DEC(self, self->m_pole);
            self->SetRotations(rotations);
            self->SetPosition(self->PositionBetweenHandsOnPole());
        }
        self->m_poleYaw = self->ComputeRelativeToPoleYaw(self->m_pole);
    }
    if (self->m_stickY > 0.3f) {
        vector3 oldGrip = self->unknown2712[self->m_movingHand];
        vector3 oldPosition = PositionOf(self);
        self->MoveActiveHandPoleClimbing(elapsed);
        vector3 move = self->PositionBetweenHandsOnPole();
        move -= PositionOf(self);
        if (!self->Move(move, 0, 0)) {
            if (self->m_pole == 0) {
                return;
            }
            self->unknown2712[self->m_movingHand] = oldGrip;
            self->SetPosition(oldPosition);
        }
        if (self->m_groundHits) {
            self->TurnPlayerByRadians(3.1415927f);
            vector3 forward = self->ForwardInWorld();
            SetLength(forward, 6.0f);
            self->SetVelocityOverride(forward, 0.2f, 1);
            self->SetMode(1);
            self->unknown2708 = 0.25f;
        } else if (startY == PositionOf(self).y) {
            self->SetMode(30);
        }
    } else if (self->m_movingHand == 0) {
        self->SetMode(77);
    } else {
        self->SetMode(78);
    }
}
