// Vexx (GJXP51) - Blower modes: suck and blow
// Range: 0x801E0D1C - 0x801E10D0 (948 bytes, 19 functions)
// Built with -mps-float. Owns .rodata 0x802862C0-0x802862CC, so the constants must stay literals.
#include "game/enemies_creature_modes.hpp"

extern "C" {
// 0x801E0D1C (12 bytes)
char* fn_801E0D1C() {
    return lbl_80286184;
}

// 0x801E0D28 (12 bytes)
char* fn_801E0D28() {
    return lbl_8028616C;
}

// 0x801E0D34 (32 bytes)
void fn_801E0D34(Blower* self) {
    fn_801E0FC4(self);
}

// 0x801E0D54 (32 bytes)
void fn_801E0D54(Blower* self) {
    fn_801E0FD4(self);
}

// 0x801E0D74 (32 bytes)
void fn_801E0D74(Blower* self) {
    fn_801E1048(self);
}

// 0x801E0D94 (32 bytes)
void fn_801E0D94(Blower* self) {
    fn_801E104C(self);
}

// 0x801E0DB4 (32 bytes)
void fn_801E0DB4(Blower* self) {
    fn_801E1058(self);
}

// 0x801E0DD4 (32 bytes)
void fn_801E0DD4(Blower* self) {
    fn_801E10CC(self);
}

// 0x801E0DF4 (48 bytes)
void fn_801E0DF4(CreatureTable* self) {
    self->table = lbl_802CBAB8;
    __dt__9CCreatureFv(self);
}

// 0x801E0E24 (128 bytes)
CreatureTable* fn_801E0E24(int type, int name, int file) {
    CreatureTable* enemy = static_cast<CreatureTable*>(operator new(1432));
    fn_801C3840(enemy, type, name, file);
    enemy->table = lbl_802CBAB8;
    enemy->radius = 0.0f;
    enemy->nearForce = 0.0f;
    enemy->farForce = 0.0f;
    enemy->force = 0.0f;
    enemy->coneAngle = 0.0f;
    enemy->blowTime = 0.0f;
    enemy->activeForce = 0.0f;
    return enemy;
}

// 0x801E0EA4 (104 bytes)
int fn_801E0EA4(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80286214) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E0F0C (92 bytes)
int DoInfrequentUpdate__9CCreatureFv(const Creature* self) {
    return Mode(self) == 5 || Mode(self) == 20 || Mode(self) == 19;
}

// 0x801E0F68 (92 bytes)
void fn_801E0F68(Creature* self) {
    int mode = x_rand2(0, 1) == 0 ? 20 : 19;
    self->V76(mode);
}

// 0x801E0FC4 (16 bytes)
void fn_801E0FC4(Blower* self) {
    self->activeForce = -self->force;
}

// 0x801E0FD4 (116 bytes)
void fn_801E0FD4(Blower* self) {
    fn_801E0A08(self);
    if (self->ModeTime() >= self->blowTime)
        self->V76(1);
}

// 0x801E1048 (4 bytes)
void fn_801E1048(Blower*) {}

// 0x801E104C (12 bytes)
void fn_801E104C(Blower* self) {
    self->activeForce = self->force;
}

// 0x801E1058 (116 bytes)
void fn_801E1058(Blower* self) {
    fn_801E0A08(self);
    if (self->ModeTime() >= self->blowTime)
        self->V76(1);
}

// 0x801E10CC (4 bytes)
void fn_801E10CC(Blower*) {}
}
