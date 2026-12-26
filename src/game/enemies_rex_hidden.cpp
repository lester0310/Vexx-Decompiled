// Vexx (GJXP51) - Third variant of the Rex, which hides: creation and modes
// Range: 0x801DBC28 - 0x801DC484 (2140 bytes, 28 functions)
// Built with -mps-float. Owns .rodata 0x8028595C-0x80285980, so the constants must stay literals.
#include "game/enemies_rex.hpp"

extern "C" {
void fn_801DB414(int construct, int priority);
// 0x801DBC28 (48 bytes)
void __dt__12CShadowCreepFv(CreatureTable* self) {
    self->table = __vt__17CBaseShadowWraith;
    __dt__9CCreatureFv(self);
}

// 0x801DBC58 (180 bytes)
RexTable* Make__12CShadowCreepFPCcPCcPCc(int type, int name, int file) {
    RexTable* self = ConstructRex(static_cast<RexTable*>(operator new(1440)), type, name, file);
    self->table = __vt__12CShadowCreep;
    self->hidden = 1;
    return self;
}

// 0x801DBD0C (148 bytes)
int ParseProperty__12CShadowCreepFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__12CShadowCreep) || ParseRex(self, parser))
        parsed = 1;
    return parsed;
}

// 0x801DBDA0 (144 bytes)
void fn_801DBDA0(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (HasTurnSetting(self))
            MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801DBE30 (56 bytes)
int TurnTowardsTarget__12CShadowCreepFf(Rex* self) {
    return self->hidden ? TurnTowardsTarget__9CCreatureFf(self) : 1;
}

// 0x801DBE68 (72 bytes)
void HandleAttackFromPlayer__12CShadowCreepFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self, int a, int b, float* value) {
    if (self->ModeId() == 21)
        *value = 0.0f;
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, a, b, value);
}

// 0x801DBEB0 (28 bytes)
void TurnOnCollisionWithPlayer__12CShadowCreepFv(Creature* self) {
    self->kinds |= 1;
    self->collisionKinds |= 8;
}

// 0x801DBECC (28 bytes)
void TurnOffCollisionWithPlayer__12CShadowCreepFf(Creature* self) {
    self->kinds &= ~1;
    self->collisionKinds &= ~8;
}

// 0x801DBEE8 (68 bytes)
int ShouldIgnoreObstacleHandling__12CShadowCreepCFv(Creature* self) {
    return ModeNumber(self) != 15 && ModeNumber(self) != 4;
}

// 0x801DBF2C (72 bytes)
void EnterSinkMode__12CShadowCreepFv(Rex* self) {
    ResetTargets__10CGeneralAiFv(self);
    fn_801D3518(&self->target1368, Player(self));
}

// 0x801DBF74 (72 bytes)
void AdvanceSinkMode__12CShadowCreepFf(Rex* self) {
    if (self->animationDone)
        self->V76(20);
}

// 0x801DBFBC (4 bytes)
void ExitSinkMode__12CShadowCreepFv() {
}

// 0x801DBFC0 (4 bytes)
void EnterIdleSinkMode__12CShadowCreepFv() {
}

// 0x801DBFC4 (172 bytes)
void AdvanceIdleSinkMode__12CShadowCreepFf(Rex* self) {
    if (ShouldHide__12CShadowCreepCFv(self))
        self->V76(21);
    else if (!self->V120())
        self->V76(22);
    else if (ShouldApproachPlayer__12CShadowCreepFv(self))
        self->V76(22);
}

// 0x801DC070 (4 bytes)
void ExitIdleSinkMode__12CShadowCreepFv() {
}

// 0x801DC074 (60 bytes)
void EnterHideMode__12CShadowCreepFv(Rex* self) {
    self->V117(0.0f);
}

// 0x801DC0B0 (84 bytes)
void ExitHideMode__12CShadowCreepFv(Rex* self) {
    SetSolid(self, 1);
    SetRendered__6CActorFi(self, 1);
    self->V116();
    self->hidden = 1;
}

// 0x801DC104 (84 bytes)
void AdvanceRecoverMode__12CShadowCreepFf(Creature* self) {
    self->bodyScale = 1.0f;
    if (self->animationDone)
        self->V76(1);
}

// 0x801DC158 (180 bytes)
void HandleSuccessfulAttack__12CShadowCreepFv(Rex* self) {
    self->hidden = 0;
    self->value1308 = self->attackTime.Pick();
    self->V76(1);
}

// 0x801DC20C (148 bytes)
int ShouldHide__12CShadowCreepCFv(Rex* self) {
    return ShouldComeOut(self);
}

// 0x801DC2A0 (128 bytes)
int ShouldApproachPlayer__12CShadowCreepFv(Rex* self) {
    if (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, Player(self)) && PlayerHasBackTurned__12CShadowCreepCFv(self) && self->V120())
        return 1;
    return 0;
}

// 0x801DC320 (4 bytes)
void EnterRise1Mode__12CShadowCreepFv() {
}

// 0x801DC324 (224 bytes)
void AdvanceRise1Mode__12CShadowCreepFf(Rex* self) {
    if (ShouldComeOut(self))
        self->V76(21);
    else if (self->animationDone)
        self->V76(1);
}

// 0x801DC404 (4 bytes)
void ExitRise1Mode__12CShadowCreepFv() {
}

// 0x801DC408 (4 bytes)
void EnterRise2Mode__12CShadowCreepFv() {
}

// 0x801DC40C (72 bytes)
void AdvanceRise2Mode__12CShadowCreepFf(Rex* self) {
    if (self->animationDone)
        self->V76(20);
}

// 0x801DC454 (4 bytes)
void ExitRise2Mode__12CShadowCreepFv() {
}

// 0x801DC458 (44 bytes)
void fn_801DC458() {
    fn_801DB414(1, 0xFFFF);
}
}
