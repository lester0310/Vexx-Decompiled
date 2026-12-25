// Vexx (GJXP51) - Jumping enemy: creation and modes
// Range: 0x801D1518 - 0x801D1B88 (1648 bytes, 25 functions)
// Built with -mps-float. Owns .rodata 0x80284858-0x80284884, so the constants must stay literals.
#include "game/enemies_flymbee.hpp"

extern "C" {
// 0x801D1518 (180 bytes)
void Setup__8CFlopperFv(Creature* self) {
    Setup__9CCreatureFv(self);
    self->V117(0.0f);
    self->V76(1);
    ResetTargets__10CGeneralAiFv(self);
    self->value1192 = -1.0f;
    self->byte944 = 1;
    self->speed = 2.0f;
    self->flags68 |= 4096;
    SetRendered__6CActorFi(self, 0);
    UseGroundInfo__6CActorFi(self, 1);
}

// 0x801D15CC (116 bytes)
void Update__8CFlopperFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801D1640 (104 bytes)
int ParseProperty__8CFlopperFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__8CFlopper) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D16A8 (132 bytes)
TwoVectorTable* Make__8CFlopperFPCcPCcPCc(int type, int name, int file) {
    TwoVectorTable* enemy = static_cast<TwoVectorTable*>(operator new(1424));
    fn_801C3840(reinterpret_cast<CreatureTable*>(enemy), type, name, file);
    enemy->table = __vt__8CFlopper;
    enemy->first.Set(0.0f, 0.0f, 0.0f);
    enemy->second.Set(0.0f, 0.0f, 0.0f);
    return enemy;
}

// 0x801D172C (4 bytes)
void EnterModeAfterCollisionWithPlayer__8CFlopperFR6CActor() {
}

// 0x801D1730 (8 bytes)
int ShouldIgnoreObstacleHandling__8CFlopperCFv() {
    return 1;
}

// 0x801D1738 (84 bytes)
void HandleAttackFromPlayer__8CFlopperFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self, int kind, int number, float* damage) {
    int mode = self->ModeId();
    if (!(mode >= 19 && mode <= 22) && mode != 10)
        *damage = 0.0f;
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, kind, number, damage);
}

// 0x801D178C (104 bytes)
int SetMode__8CFlopperFi(Creature* self, int mode) {
    if (mode != 16 && mode != 10 && mode != 23 && mode != 21 && self->ModeId() == 20)
        return 0;
    return sym_CCreature_SetMode(self, mode);
}

// 0x801D17F4 (16 bytes)
void TurnOnCollisionWithPlayer__8CFlopperFv(Creature* self) {
    self->settings548 &= ~8;
}

// 0x801D1804 (16 bytes)
void TurnOffCollisionWithPlayer__8CFlopperFf(Creature* self) {
    self->settings548 |= 8;
}

// 0x801D1814 (56 bytes)
void EnterPatrolOrNextBestMode__8CFlopperFv(Creature* self) {
    self->V76(1);
}

// 0x801D184C (56 bytes)
void ExitAttackMode__8CFlopperFv(Creature* self) {
    ExitAttackMode__9CCreatureFv(self);
    self->value1192 = -1.0f;
}

// 0x801D1884 (104 bytes)
void EnterBumpMode__8CFlopperFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
    self->V116();
    SetRendered__6CActorFi(self, 1);
    self->value800 = 1.5f;
    self->value796 = 0.01f;
}

// 0x801D18EC (72 bytes)
void AdvanceBumpMode__8CFlopperFf(Creature* self) {
    if (self->animationDone)
        self->V76(21);
}

// 0x801D1934 (20 bytes)
void ExitBumpMode__8CFlopperFv(Creature* self) {
    self->value800 = 1.0f;
    self->value796 = 1.0f;
}

// 0x801D1948 (64 bytes)
void EnterLookAroundMode__8CFlopperFv(Creature* self) {
    self->collisionKinds |= 8;
    self->collisionMask &= ~8;
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(self, 512);
}

// 0x801D1988 (72 bytes)
void AdvanceLookAroundMode__8CFlopperFf(Creature* self) {
    if (self->animationDone)
        self->V76(22);
}

// 0x801D19D0 (64 bytes)
void ExitLookAroundMode__8CFlopperFv(Creature* self) {
    self->collisionKinds &= ~8;
    self->collisionMask |= 8;
    RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(self, 512);
}

// 0x801D1A10 (12 bytes)
void EnterJumpMode__8CFlopperFv(Creature* self) {
    self->byte943 = 0;
}

// 0x801D1A1C (92 bytes)
void ExitJumpMode__8CFlopperFv(Creature* self) {
    self->V117(0.0f);
    SetRendered__6CActorFi(self, 0);
    self->byte943 = 1;
}

// 0x801D1A78 (32 bytes)
void EnterHoldPositionMode__8CFlopperFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801D1A98 (4 bytes)
void ExitHoldPositionMode__8CFlopperFv(Creature*) {
}

// 0x801D1A9C (92 bytes)
void EnterStunHighMode__8CFlopperFv(Creature* self) {
    EnterStunHighMode__9CCreatureFv(self);
    self->settings548 &= ~8;
    self->collisionMask |= 8;
    self->kinds |= 1;
    SetRendered__6CActorFi(self, 1);
}

// 0x801D1AF8 (100 bytes)
void ExitStunHighMode__8CFlopperFv(Creature* self) {
    ExitStunHighMode__9CCreatureFv(self);
    self->V117(0.0f);
    self->collisionMask &= ~8;
    SetRendered__6CActorFi(self, 0);
}

// 0x801D1B5C (44 bytes)
void fn_801D1B5C() {
    fn_801D12C8(1, 0xFFFF);
}
}
