// Vexx (GJXP51) - Enemy that turns its head: update and modes
// Range: 0x801DE38C - 0x801DE720 (916 bytes, 13 functions)
// Built with -mps-float. Owns .rodata 0x80285CE4-0x80285CF8, so the constants must stay literals.
#include "game/enemies_stalkers.hpp"

extern "C" {
void fn_801C84A0(Creature*, Attacker*);
// 0x801DE38C (12 bytes)
const void* fn_801DE38C() {
    return lbl_80285C28;
}

// 0x801DE398 (12 bytes)
const void* fn_801DE398() {
    return lbl_80285C20;
}

// 0x801DE3A4 (48 bytes)
void fn_801DE3A4(LookerTable* self, int) {
    self->table = lbl_802CAD68;
    fn_801C3900(reinterpret_cast<CreatureTable*>(self));
}

// 0x801DE3D4 (148 bytes)
void fn_801DE3D4(Creature* self, float time) {
    if (!Player(self))
        return;
    fn_800D6328(self, 13);
    fn_801C6DAC(self, time);
    fn_801C7148(self, time);
    self->V122(time);
    fn_801C4A18(self, time);
}

// 0x801DE468 (104 bytes)
int fn_801DE468(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80285C60))
        parsed = 1;
    else if (fn_801CDF4C(self, parser))
        parsed = 1;
    return parsed;
}

// 0x801DE4D0 (100 bytes)
void fn_801DE4D0(Creature* self, int a) {
    fn_801CD598(self, a);
    fn_800D62B8(self, 13, fn_801DD6F4, self, 0);
    self->V76(2);
}

// 0x801DE534 (76 bytes)
void fn_801DE534(Creature* self, Attacker* attacker) {
    fn_801C84A0(self, attacker);
    self->V117(1.0f);
}

// 0x801DE580 (40 bytes)
void fn_801DE580(Creature* self) {
    self->collisionKinds |= 8;
    self->settings548 &= ~8;
    self->value928 = 0.0f;
}

// 0x801DE5A8 (32 bytes)
void fn_801DE5A8(Creature* self, float value) {
    self->value928 = value;
    self->collisionKinds &= ~8;
    self->settings548 |= 8;
}

// 0x801DE5C8 (200 bytes)
void fn_801DE5C8(Creature* self) {
    if (self->ModeId() == 5) {
        self->value1308 = self->attackTime.Pick();
        self->V76(12);
    }
}

// 0x801DE690 (8 bytes)
int fn_801DE690() {
    return 0;
}

// 0x801DE698 (84 bytes)
void fn_801DE698(Creature* self) {
    self->bodyScale = 1.0f;
    if (self->countdown.expired)
        self->V76(2);
}

// 0x801DE6EC (52 bytes)
void fn_801DE6EC(Creature* self) {
    self->V55();
}
}
