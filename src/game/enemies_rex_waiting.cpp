// Vexx (GJXP51) - Second variant of the Rex: creation and modes
// Range: 0x801DB7AC - 0x801DBC28 (1148 bytes, 24 functions)
// Built with -mps-float. Owns .rodata 0x80285944-0x80285954, so the constants must stay literals.
#include "game/enemies_rex.hpp"

extern "C" {
// 0x801DB7AC (48 bytes)
void __dt__13CShadowWraithFv(CreatureTable* self) {
    self->table = lbl_802CA010;
    __dt__9CCreatureFv(self);
}

// 0x801DB7DC (176 bytes)
RexTable* Make__13CShadowWraithFPCcPCcPCc(int type, int name, int file) {
    RexTable* self = ConstructRex(static_cast<RexTable*>(operator new(1432)), type, name, file);
    self->table = lbl_802C9960;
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
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80285784) || ParseRex(self, parser))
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
    return lbl_802857F4;
}

// 0x801DBA3C (12 bytes)
const char* ModeHierarchy__12CShadowCreepCFv() {
    return lbl_802857C0;
}

// 0x801DBA48 (32 bytes)
void fn_801DBA48(Rex* self) {
    fn_801DBF2C(self);
}

// 0x801DBA68 (32 bytes)
void fn_801DBA68(Rex* self) {
    fn_801DBF74(self);
}

// 0x801DBA88 (32 bytes)
void fn_801DBA88() {
    fn_801DBFBC();
}

// 0x801DBAA8 (32 bytes)
void fn_801DBAA8() {
    fn_801DBFC0();
}

// 0x801DBAC8 (32 bytes)
void fn_801DBAC8(Rex* self) {
    AdvanceHideMode__12CShadowCreepFf(self);
}

// 0x801DBAE8 (32 bytes)
void fn_801DBAE8() {
    fn_801DC070();
}

// 0x801DBB08 (32 bytes)
void fn_801DBB08(Rex* self) {
    fn_801DC074(self);
}

// 0x801DBB28 (32 bytes)
void fn_801DBB28(Rex* self) {
    fn_801DAFBC(self);
}

// 0x801DBB48 (32 bytes)
void fn_801DBB48(Rex* self) {
    fn_801DC0B0(self);
}

// 0x801DBB68 (32 bytes)
void fn_801DBB68() {
    fn_801DC320();
}

// 0x801DBB88 (32 bytes)
void fn_801DBB88(Rex* self) {
    fn_801DC324(self);
}

// 0x801DBBA8 (32 bytes)
void fn_801DBBA8() {
    fn_801DC404();
}

// 0x801DBBC8 (32 bytes)
void fn_801DBBC8() {
    fn_801DC408();
}

// 0x801DBBE8 (32 bytes)
void fn_801DBBE8(Rex* self) {
    fn_801DC40C(self);
}

// 0x801DBC08 (32 bytes)
void fn_801DBC08() {
    fn_801DC454();
}
}
