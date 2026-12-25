// Vexx (GJXP51) - Span Area 1: fn_801706d0
// Address: 0x801706D0 - 0x80170988 (size 0x2B8)
// Symbol: PoleIdleAdvance__13CPlayerObjectFR6CActorf
// Needs .rodata split 0x8027A27C-0x8027A294 (0.0f, 0.01f, 0.3f, 0.017453292f,
// 0.7f, 0.1f — owned exclusively by this unit).

#include "game/player.hpp"

extern "C" {
    extern const float fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND; // 360.0f

    float fn_80196DEC(void*, void*);
    int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
        void*, CCollision&, void*, int, const vector3&, const vector3&, float);
}

static inline float AbsF(float x) {
    return x < 0.0f ? -x : x;
}

// Retail has 8 more bytes of stack than the record needs.
struct ProbeHit {
    CCollision collision;
    char unused[8];
};

void CPlayerObject::PoleIdleAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    int res = (self->KeepOnPoleWhileClimbingIt(dt) == 0);

    CActorMode* pState = self->m_mode.Get();
    float timer = pState ? pState->m_time : 0.0f;
    if (timer < 0.01f) {
        return;
    }

    if (self->m_pole->m_isActive == 0) {
        self->SetMode(1);
        return;
    }

    if (self->m_stickY > 0.3f) {
        switch (self->m_movingHand) {
        case 0:
            self->SetMode(74);
            break;
        case 1:
            self->SetMode(75);
            break;
        case 2:
        default:
            self->m_movingHand = 0;
            self->SetMode(74);
            break;
        }
        return;
    }

    float stickX = self->m_stickX;
    if (AbsF(stickX) > 0.3f) {
        self->TurnPlayerByRadians(stickX * (fPLAYER_POLE_CLIMB_TURN_DEGS_PER_SECOND * 0.017453292f) * dt);

        vector3 newPos = self->PositionBetweenHandsOnPole();
        vector3 delta = newPos;
        const vector3& pos = self->m_position;
        delta.x -= pos.x;
        delta.y -= pos.y;
        delta.z -= pos.z;

        if (self->Move(delta, 0, 0) == 0) {
            radian3 rot;
            self->GetRotations(&rot);
            rot.y = fn_80196DEC(self, self->m_pole);
            self->SetRotations(rot);

            vector3 pos2 = self->PositionBetweenHandsOnPole();
            self->SetPosition(pos2);
        }

        self->m_poleYaw = self->ComputeRelativeToPoleYaw(self->m_pole);
    }

    if (AbsF(self->m_stickY) > 0.3f && res == 0) {
        vector3 start = self->m_position;
        vector3 dir(0.0f, 0.7f, 0.0f);
        ProbeHit hit;
        if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                self->m_level, hit.collision, self, 3, start, dir, 0.1f) == 0) {
            self->SetMode(73);
        }
    }
}
