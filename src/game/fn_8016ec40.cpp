

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A1C0; // 0.0f
extern const float lbl_8027A1C4; // 15.0f
extern const float lbl_8027A1C8; // 0.1f

int link__t8safe_ptr1Z6CActorP6CActor(void* sp, void* actor); // result ignored; int return sets arg order
void fn_80197400(void* self, int flag);
void Clear__20CRecentPlayerAttacks(void* attacks);
float x_sqrt__Ff(float x);

}

void CPlayerObject::FuryAttackAdvance(CActor& actor, float dt) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->ReduceVelocity(dt);

    if (self->unknown2124 == 0) {
        self->m_target.Link(0);
        self->Fall(1);
        return;
    }

    if (self->unknown2656 > self->m_parameters.fFuryButtonTimeout || self->m_furyPunches >= *reinterpret_cast<const int*>(&self->m_parameters.fFuryMaxPunches)) {
        self->m_furyEnds = 1;
    }

    if (self->m_animationHasEnded == 0) return;

    float zero = lbl_8027A1C0;
    float timer = self->m_furyTimer;
    if (timer > zero) {
        self->m_furyTimer = timer - dt;
        return;
    }
    if (self->m_furyEnds != 0) {
        self->SetMode(223);
        return;
    }
    const float* pk = &lbl_8027A1C4;
    ((CPlayerObject*)self)->EndAttack();
    self->StartAttack(static_cast<CPlayerAttack::PlayerAttackType>(1));
    Clear__20CRecentPlayerAttacks(self->m_recentAttacks);

    vector3 fwd = self->ForwardInWorld();
    vector3* pFwd = &fwd; // set after the call: no cse with &fwd, sched1 hoists it
    float targetLen = *pk;
    float len = x_sqrt__Ff(fwd.x * fwd.x + pFwd->y * pFwd->y + pFwd->z * pFwd->z);
    float t; // set twice: keeps the if/else (jump.c) alive
    float mult;
    if (len > zero) {
        t = targetLen / len;
        mult = t;
    } else {
        mult = zero;
    }
    t = pFwd->x * mult;
    float y = pFwd->y * mult;
    float z = pFwd->z * mult;
    pFwd->x = t;
    pFwd->y = y;
    pFwd->z = z;

    self->SetVelocityOverride(fwd, lbl_8027A1C8, 1);

    int anim = 221;
    int state = self->m_furyHand;
    if (state == 1) {
        self->m_furyHand = 2;
        anim = 222;
    } else if (state == 2) {
        self->m_furyHand = 1;
    } else {
        self->m_furyHand = 2;
        anim = 222;
    }
    self->PlayAnyModeAnimationFrom(anim);
    self->m_furyTimer = self->m_parameters.fFuryPunchEndHoldTime;
    self->m_furyPunches += 1;
}
