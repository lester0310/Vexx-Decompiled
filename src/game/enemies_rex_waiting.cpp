// Vexx (GJXP51) - Second variant of the Rex: creation and modes
// Range: 0x801DB7AC - 0x801DBC28 (1148 bytes, 24 functions)
// Built with -mps-float. Owns .rodata 0x80285944-0x80285954, so the constants must stay literals.
#include "game/enemies_rex.hpp"

extern "C" {
// 0x801DB7AC (48 bytes)
void __dt__13CShadowWraithFv(CreatureTable* self) {
    self->table = __vt__17CBaseShadowWraith;
    __dt__9CCreatureFv(self);
}

// 0x801DB7DC (176 bytes)
RexTable* Make__13CShadowWraithFPCcPCcPCc(int type, int name, int file) {
    RexTable* self = ConstructRex(static_cast<RexTable*>(operator new(1432)), type, name, file);
    self->table = __vt__13CShadowWraith;
    return self;
}

// 0x801DB88C (172 bytes)
void HandleSuccessfulAttack__13CShadowWraithFv(Creature* self) {
    self->value1308 = self->attackTime.Pick();
    self->V76(2);
}

// 0x801DB938 (148 bytes)
int ParseProperty__13CShadowWraithFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__13CShadowWraith) || ParseRex(self, parser))
        parsed = 1;
    return parsed;
}

// 0x801DB9CC (4 bytes)
void HandleBeingHurt__13CShadowWraithFv() {
}

// 0x801DB9D0 (32 bytes)
void TargetPlayer__13CShadowWraithFP6CActor(int self, int time) {
    TargetPlayer__9CCreatureFP6CActor(self, time);
}

// 0x801DB9F0 (64 bytes)
void EnterAttackOrNextBestMode__13CShadowWraithFv(Rex* self) {
    AttemptToAttackActor__17CBaseShadowWraithFP6CActor(self, Player(self));
}

// 0x801DBA30 (12 bytes)
const char* ModeTable__12CShadowCreepCFv() {
    return m_ModeTable__12CShadowCreep;
}

// 0x801DBA3C (12 bytes)
const char* ModeHierarchy__12CShadowCreepCFv() {
    return m_ModeHierarchy__12CShadowCreep;
}

// 0x801DBA48 (32 bytes)
void EnterSink__12CShadowCreepFR6CActor(Rex* self) {
    EnterSinkMode__12CShadowCreepFv(self);
}

// 0x801DBA68 (32 bytes)
void AdvanceSink__12CShadowCreepFR6CActorf(Rex* self) {
    AdvanceSinkMode__12CShadowCreepFf(self);
}

// 0x801DBA88 (32 bytes)
void ExitSink__12CShadowCreepFR6CActor() {
    ExitSinkMode__12CShadowCreepFv();
}

// 0x801DBAA8 (32 bytes)
void EnterIdleSink__12CShadowCreepFR6CActor() {
    EnterIdleSinkMode__12CShadowCreepFv();
}

// 0x801DBAC8 (32 bytes)
void AdvanceIdleSink__12CShadowCreepFR6CActorf(Rex* self) {
    AdvanceIdleSinkMode__12CShadowCreepFf(self);
}

// 0x801DBAE8 (32 bytes)
void ExitIdleSink__12CShadowCreepFR6CActor() {
    ExitIdleSinkMode__12CShadowCreepFv();
}

// 0x801DBB08 (32 bytes)
void EnterHide__12CShadowCreepFR6CActor(Rex* self) {
    EnterHideMode__12CShadowCreepFv(self);
}

// 0x801DBB28 (32 bytes)
void AdvanceHide__12CShadowCreepFR6CActorf(Rex* self) {
    AdvanceHideMode__12CShadowCreepFf(self);
}

// 0x801DBB48 (32 bytes)
void ExitHide__12CShadowCreepFR6CActor(Rex* self) {
    ExitHideMode__12CShadowCreepFv(self);
}

// 0x801DBB68 (32 bytes)
void EnterRise1__12CShadowCreepFR6CActor() {
    EnterRise1Mode__12CShadowCreepFv();
}

// 0x801DBB88 (32 bytes)
void AdvanceRise1__12CShadowCreepFR6CActorf(Rex* self) {
    AdvanceRise1Mode__12CShadowCreepFf(self);
}

// 0x801DBBA8 (32 bytes)
void ExitRise1__12CShadowCreepFR6CActor() {
    ExitRise1Mode__12CShadowCreepFv();
}

// 0x801DBBC8 (32 bytes)
void EnterRise2__12CShadowCreepFR6CActor() {
    EnterRise2Mode__12CShadowCreepFv();
}

// 0x801DBBE8 (32 bytes)
void AdvanceRise2__12CShadowCreepFR6CActorf(Rex* self) {
    AdvanceRise2Mode__12CShadowCreepFf(self);
}

// 0x801DBC08 (32 bytes)
void ExitRise2__12CShadowCreepFR6CActor() {
    ExitRise2Mode__12CShadowCreepFv();
}
}
