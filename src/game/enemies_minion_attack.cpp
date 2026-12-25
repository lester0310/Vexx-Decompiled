// Vexx (GJXP51) - Minion: attack
// Range: 0x801DC5F0 - 0x801DCC10 (1568 bytes, 20 functions)
// Built with -mps-float. Owns .rodata 0x80285B40-0x80285B58 and .bss 0x8031EC94-0x8031EC9C, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
// 0x801DC5F0 (628 bytes)
// Can the minion attack? It must look at the player; with a long weapon nothing may stand between the two.
int TargetIsWithinAttackRange__13CShadowMinionCFf(Minion* self, float time) {
    static float narrow = x_cos__Ff(0.5235988f);    // cosine of 30 degrees
    Vec3 way = Player(self)->Position();
    way -= self->Position();
    Vec3 forward = ForwardInWorld__6CActorCFv(self);
    NormalizeFlat(way);
    NormalizeFlat(forward);
    if (Dot(forward, way) > narrow) {
        if (WeaponKind(self) == 5) {
            Vec3 path = Player(self)->Position();
            path -= self->Position();
            Collision collision;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(self->level, collision, self, 290, self->Position(), path, 0.0f))
                return 0;
        }
        return TargetIsWithinAttackRange__9CCreatureCFf(self, time);
    }
    return 0;
}

// 0x801DC864 (172 bytes)
int DoAttack__13CShadowMinionFv(Creature* self) {
    int kind = WeaponKind(self);
    int entered = 0;
    switch (kind) {
        case 1:
        case 2:
            entered = self->V76(19);
            break;
        case 3:
        case 4:
            entered = self->V76(20);
            break;
        case 5:
            entered = self->V76(21);
            break;
    }
    return entered;
}

// 0x801DC910 (264 bytes)
void EnterEvadeMode__13CShadowMinionFv(Creature* self) {
    Creature* player = Player(self);
    self->StartCountdown(self->range712.Pick());
    fn_801D3518(&self->target1312, player);
    fn_801D3518(&self->target1368, player);
    fn_801D3518(&self->target, 0);
    self->speedScale = 0.0f;
    self->speedRate = 0.0f;
    self->bodyScale = 1.0f;
}

// 0x801DCA18 (12 bytes)
const void* ModeTable__13CShadowMinionCFv() {
    return m_ModeTable__13CShadowMinion;
}

// 0x801DCA24 (12 bytes)
const void* ModeHierarchy__13CShadowMinionCFv() {
    return m_ModeHierarchy__13CShadowMinion;
}

// 0x801DCA30 (32 bytes)
void EnterIdleLook__13CShadowMinionFR6CActor() {
    EnterIdleLookMode__13CShadowMinionFv();
}

// 0x801DCA50 (32 bytes)
void AdvanceIdleLook__13CShadowMinionFR6CActorf(Creature* self) {
    AdvanceIdleLookMode__13CShadowMinionFf(self);
}

// 0x801DCA70 (32 bytes)
void ExitIdleLook__13CShadowMinionFR6CActor() {
    ExitIdleLookMode__13CShadowMinionFv();
}

// 0x801DCA90 (32 bytes)
void EnterSwingLow__13CShadowMinionFR6CActor(Creature* self) {
    EnterSwingLowMode__13CShadowMinionFv(self);
}

// 0x801DCAB0 (32 bytes)
void AdvanceSwingLow__13CShadowMinionFR6CActorf(Creature* self) {
    AdvanceSwingLowMode__13CShadowMinionFf(self);
}

// 0x801DCAD0 (32 bytes)
void ExitSwingLow__13CShadowMinionFR6CActor(Creature* self) {
    ExitSwingLowMode__13CShadowMinionFv(self);
}

// 0x801DCAF0 (32 bytes)
void EnterSwingHigh__13CShadowMinionFR6CActor(Creature* self) {
    EnterSwingHighMode__13CShadowMinionFv(self);
}

// 0x801DCB10 (32 bytes)
void AdvanceSwingHigh__13CShadowMinionFR6CActorf(Creature* self) {
    AdvanceSwingHighMode__13CShadowMinionFf(self);
}

// 0x801DCB30 (32 bytes)
void ExitSwingHigh__13CShadowMinionFR6CActor(Creature* self) {
    ExitSwingHighMode__13CShadowMinionFv(self);
}

// 0x801DCB50 (32 bytes)
void EnterThrow__13CShadowMinionFR6CActor(Creature* self) {
    EnterThrowMode__13CShadowMinionFv(self);
}

// 0x801DCB70 (32 bytes)
void AdvanceThrow__13CShadowMinionFR6CActorf(Creature* self) {
    AdvanceThrowMode__13CShadowMinionFf(self);
}

// 0x801DCB90 (32 bytes)
void ExitThrow__13CShadowMinionFR6CActor() {
    ExitThrowMode__13CShadowMinionFv();
}

// 0x801DCBB0 (32 bytes)
void EnterIdleAttack__13CShadowMinionFR6CActor() {
    EnterIdleAttackMode__13CShadowMinionFv();
}

// 0x801DCBD0 (32 bytes)
void AdvanceIdleAttack__13CShadowMinionFR6CActorf(Creature* self) {
    AdvanceIdleAttackMode__13CShadowMinionFf(self);
}

// 0x801DCBF0 (32 bytes)
void ExitIdleAttack__13CShadowMinionFR6CActor() {
    ExitIdleAttackMode__13CShadowMinionFv();
}
}
