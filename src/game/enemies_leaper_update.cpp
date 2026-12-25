// Vexx (GJXP51) - Leaping enemy: update and modes
// Range: 0x801C2D94 - 0x801C3378 (1508 bytes, 24 functions)
// Built with -mps-float. Owns .rodata 0x802830EC-0x802830FC, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C2D94 (60 bytes)
void Setup__14CBoulderDasherFv(Creature* self) {
    self->byte944 = 1;
    self->fixedSpeeds = 1;
    self->value1192 = -1.0f;
    Setup__9CCreatureFv(self);
}

// 0x801C2DD0 (144 bytes)
void Update__14CBoulderDasherFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (HasTurnSetting(self))
            MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801C2E60 (60 bytes)
void DetectAndTargetPlayer__14CBoulderDasherFv(Creature* self) {
    if (self->ModeId() != 5)
        DetectAndTargetPlayer__9CCreatureFv(self);
}

// 0x801C2E9C (104 bytes)
int ParseProperty__14CBoulderDasherFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__14CBoulderDasher) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801C2F04 (36 bytes)
int BounceAndDamagePlayerOnCollision__14CBoulderDasherCFv(Creature* self) {
    return self->ModeId() == 20;
}

// 0x801C2F28 (4 bytes)
void EnterModeAfterCollisionWithPlayer__14CBoulderDasherFR6CActor() {
}

// 0x801C2F2C (68 bytes)
int ShouldIgnoreObstacleHandling__14CBoulderDasherCFv(Creature* self) {
    return ModeNumber(self) == 20 || ModeNumber(self) == 21;
}

// 0x801C2F70 (4 bytes)
void HandleBeingHurt__14CBoulderDasherFv() {
}

// 0x801C2F74 (148 bytes)
void AdvanceIdleMode__14CBoulderDasherFf(Creature* self, float time) {
    if (HasSetting8(self) && self->animationDone) {
        self->V76(0);
        self->V76(1);
    } else {
        AdvanceIdleMode__9CCreatureFf(self, time);
    }
}

// 0x801C3008 (148 bytes)
int EnterApproachOrNextBestMode__14CBoulderDasherFv(Creature* self) {
    if (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self)))
        return self->V76(4);
    if (self->ModeId() == 18)
        return self->V76(2);
    return 0;
}

// 0x801C309C (8 bytes)
int EnterAttackOrNextBestMode__14CBoulderDasherFv() {
    return 0;
}

// 0x801C30A4 (68 bytes)
void EnterApproachMode__14CBoulderDasherFv(Creature* self) {
    EnterApproachMode__9CCreatureFv(self);
    SetTargets__10CGeneralAiFP6CActor(self, Player(self));
}

// 0x801C30E8 (32 bytes)
void EnterPrepareToJumpMode__14CBoulderDasherFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801C3108 (72 bytes)
void AdvancePrepareToJumpMode__14CBoulderDasherFf(Creature* self) {
    if (self->animationDone)
        self->V76(5);
}

// 0x801C3150 (4 bytes)
void ExitPrepareToJumpMode__14CBoulderDasherFv() {
}

// 0x801C3154 (48 bytes)
void ExitAttackMode__14CBoulderDasherFv(Creature* self) {
    self->speed = 1.0f;
    ExitAttackMode__9CCreatureFv(self);
}

// 0x801C3184 (4 bytes)
void EnterHitGroundMode__14CBoulderDasherFv() {
}

// 0x801C3188 (116 bytes)
void AdvanceHitGroundMode__14CBoulderDasherFf(Creature* self) {
    const float shortest = 0.1f;
    ResetTargets__10CGeneralAiFv(self);
    if (self->ModeTime() > shortest)
        self->V76(21);
}

// 0x801C31FC (40 bytes)
void ExitHitGroundMode__14CBoulderDasherFv(Creature* self) {
    self->settings548 &= ~0x20;
    self->collisionMask &= ~8;
    self->collisionKinds |= 8;
}

// 0x801C3224 (84 bytes)
void AdvanceUncurlMode__14CBoulderDasherFf(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    if (self->animationDone)
        self->V76(8);
}

// 0x801C3278 (68 bytes)
void EnterStunnedMode__14CBoulderDasherFv(Creature* self) {
    CommonStunSetup__9CCreatureFv(self);
    self->V116();
}

// 0x801C32BC (84 bytes)
void AdvanceStunnedMode__14CBoulderDasherFf(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    if (self->countdown.expired)
        self->V76(12);
}

// 0x801C3310 (32 bytes)
void EnterRecoverMode__14CBoulderDasherFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801C3330 (72 bytes)
void AdvanceRecoverMode__14CBoulderDasherFf(Creature* self) {
    if (self->animationDone)
        self->V76(2);
}
}
