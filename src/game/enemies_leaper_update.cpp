// Vexx (GJXP51) - Leaping enemy: update and modes
// Range: 0x801C2D94 - 0x801C3378 (1508 bytes, 24 functions)
// Built with -mps-float. Owns .rodata 0x802830EC-0x802830FC, so the constants must stay literals.
#include "game/enemies_electricute.hpp"

extern "C" {
// 0x801C2D94 (60 bytes)
void fn_801C2D94(Creature* self) {
    self->byte944 = 1;
    self->fixedSpeeds = 1;
    self->value1192 = -1.0f;
    fn_801C3A0C(self);
}

// 0x801C2DD0 (144 bytes)
void fn_801C2DD0(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (HasTurnSetting(self))
            fn_801C7148(self, time);
        self->V122(time);
        fn_801C4A18(self, time);
    }
}

// 0x801C2E60 (60 bytes)
void fn_801C2E60(Creature* self) {
    if (self->ModeId() != 5)
        fn_801C693C(self);
}

// 0x801C2E9C (104 bytes)
int fn_801C2E9C(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_8028309C) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801C2F04 (36 bytes)
int fn_801C2F04(Creature* self) {
    return self->ModeId() == 20;
}

// 0x801C2F28 (4 bytes)
void fn_801C2F28() {
}

// 0x801C2F2C (68 bytes)
int fn_801C2F2C(Creature* self) {
    return ModeNumber(self) == 20 || ModeNumber(self) == 21;
}

// 0x801C2F70 (4 bytes)
void fn_801C2F70() {
}

// 0x801C2F74 (148 bytes)
void fn_801C2F74(Creature* self, float time) {
    if (HasSetting8(self) && self->animationDone) {
        self->V76(0);
        self->V76(1);
    } else {
        fn_801CE820(self, time);
    }
}

// 0x801C3008 (148 bytes)
int fn_801C3008(Creature* self) {
    if (!fn_801C80E4(self, Player(self)))
        return self->V76(4);
    if (self->ModeId() == 18)
        return self->V76(2);
    return 0;
}

// 0x801C309C (8 bytes)
int fn_801C309C() {
    return 0;
}

// 0x801C30A4 (68 bytes)
void fn_801C30A4(Creature* self) {
    fn_801CAAA4(self);
    fn_801CF914(self, Player(self));
}

// 0x801C30E8 (32 bytes)
void fn_801C30E8(Creature* self) {
    fn_801CF960(self);
}

// 0x801C3108 (72 bytes)
void fn_801C3108(Creature* self) {
    if (self->animationDone)
        self->V76(5);
}

// 0x801C3150 (4 bytes)
void fn_801C3150() {
}

// 0x801C3154 (48 bytes)
void fn_801C3154(Creature* self) {
    self->speed = 1.0f;
    fn_801CEA34(self);
}

// 0x801C3184 (4 bytes)
void fn_801C3184() {
}

// 0x801C3188 (116 bytes)
void fn_801C3188(Creature* self) {
    const float shortest = 0.1f;
    fn_801CF960(self);
    if (self->ModeTime() > shortest)
        self->V76(21);
}

// 0x801C31FC (40 bytes)
void fn_801C31FC(Creature* self) {
    self->settings548 &= ~0x20;
    self->collisionMask &= ~8;
    self->collisionKinds |= 8;
}

// 0x801C3224 (84 bytes)
void fn_801C3224(Creature* self) {
    fn_801CF960(self);
    if (self->animationDone)
        self->V76(8);
}

// 0x801C3278 (68 bytes)
void fn_801C3278(Creature* self) {
    fn_801CB6F0(self);
    self->V116();
}

// 0x801C32BC (84 bytes)
void fn_801C32BC(Creature* self) {
    fn_801CF960(self);
    if (self->countdown.expired)
        self->V76(12);
}

// 0x801C3310 (32 bytes)
void fn_801C3310(Creature* self) {
    fn_801CF960(self);
}

// 0x801C3330 (72 bytes)
void fn_801C3330(Creature* self) {
    if (self->animationDone)
        self->V76(2);
}
}
