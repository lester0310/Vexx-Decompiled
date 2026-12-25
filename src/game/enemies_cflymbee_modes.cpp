// Vexx (GJXP51) - Flymbee and carrier: creation and modes
// Range: 0x801D2A14 - 0x801D325C (2120 bytes, 33 functions)
// Built with -mps-float. Owns .rodata 0x80284A48-0x80284A6C, so the constants must stay literals.
#include "game/enemies_flymbee.hpp"

extern "C" {
// 0x801D2A14 (92 bytes)
void fn_801D2A14(int construct, int priority) {
    if (priority == 0xFFFF && construct != 0) {
        lbl_8031EBE0 = 0;
        float& cosine = lbl_8031EBE4;
        cosine = x_cos__Ff(0.7853982f);
    }
}

// 0x801D2A70 (72 bytes)
void fn_801D2A70(int type, int name, int file) {
    fn_801D2BA0(static_cast<FlymbeeTable*>(operator new(1416)), type, name, file);
}

// 0x801D2AB8 (8 bytes)
int fn_801D2AB8() {
    return 0;
}

// 0x801D2AC0 (72 bytes)
void fn_801D2AC0(int type, int name, int file) {
    fn_801D2EC0(static_cast<CarrierTable*>(operator new(1432)), type, name, file);
}

// 0x801D2B08 (64 bytes)
int fn_801D2B08() {
    return lbl_80284A6C[x_rand2(0, 2)];
}

// 0x801D2B48 (64 bytes)
int fn_801D2B48() {
    return ApproachAnimationOverlays[x_rand2(0, 2)];
}

// 0x801D2B88 (12 bytes)
const char* fn_801D2B88() {
    return lbl_80284900;
}

// 0x801D2B94 (12 bytes)
const char* fn_801D2B94() {
    return lbl_802848F8;
}

// 0x801D2BA0 (88 bytes)
FlymbeeTable* fn_801D2BA0(FlymbeeTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = lbl_802C4978;
    self->approachTime = -1.0f;
    self->charges = 0;
    self->stopped = 0;
    self->chargesAgain = 0;
    return self;
}

// 0x801D2BF8 (48 bytes)
void fn_801D2BF8(CreatureTable* self) {
    self->table = lbl_802C4978;
    fn_801C3900(self);
}

// 0x801D2C28 (52 bytes)
void fn_801D2C28(Creature* self) {
    fn_801C3A0C(self);
    self->byte943 = 0;
}

// 0x801D2C5C (116 bytes)
void fn_801D2C5C(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        fn_801C7148(self, time);
        self->V122(time);
        fn_801C4A18(self, time);
    }
}

// 0x801D2CD0 (104 bytes)
int fn_801D2CD0(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80284920) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D2D38 (8 bytes)
int fn_801D2D38() {
    return 0;
}

// 0x801D2D40 (72 bytes)
int fn_801D2D40(Creature* self) {
    int mode = self->ModeId();
    int result = 0;
    if (mode != 7)
        result = fn_801C5C48(self);
    return result;
}

// 0x801D2D88 (4 bytes)
void fn_801D2D88() {
}

// 0x801D2D8C (72 bytes)
void fn_801D2D8C(Flymbee* self, int mode) {
    if (mode != 0) {
        if (mode == 7)
            self->charges++;
        else
            self->charges = 0;
    }
    sym_CCreature_SetMode(self, mode);
}

// 0x801D2DD4 (72 bytes)
void fn_801D2DD4(Flymbee* self) {
    int next = self->mode ? self->mode->words[0] : 0;
    if (next == 7)
        self->approachTime = 0.0f;
    fn_801CAAA4(self);
}

// 0x801D2E1C (48 bytes)
void sym_CFlymbee_ExitApproachMode(Flymbee* self) {
    self->approachTime = -1.0f;
    sym_CCreature_ExitApproachMode(self);
}

// 0x801D2E4C (52 bytes)
void fn_801D2E4C(Flymbee* self) {
    fn_801CEA30(self);
    self->chargesAgain = 0;
}

// 0x801D2E80 (40 bytes)
void fn_801D2E80(Flymbee* self) {
    self->stopped = 0;
    fn_801CEA2C(self);
}

// 0x801D2EA8 (12 bytes)
const char* fn_801D2EA8() {
    return lbl_80284968;
}

// 0x801D2EB4 (12 bytes)
const char* fn_801D2EB4() {
    return lbl_80284960;
}

// 0x801D2EC0 (116 bytes)
CarrierTable* fn_801D2EC0(CarrierTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = lbl_802C42D0;
    self->offset.Set(0.0f, 0.0f, 0.0f);
    self->start.Set(0.0f, 0.0f, 0.0f);
    self->liftTime = -1.0f;
    self->speed = 0.0f;
    return self;
}

// 0x801D2F34 (48 bytes)
void fn_801D2F34(CreatureTable* self) {
    self->table = lbl_802C42D0;
    fn_801C3900(self);
}

// 0x801D2F64 (52 bytes)
void fn_801D2F64(Creature* self) {
    fn_801C3A0C(self);
    self->byte943 = 0;
}

// 0x801D2F98 (156 bytes)
void fn_801D2F98(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (self->ModeId() != 5)
            self->bodyScale = 0.0f;
        fn_801C7148(self, time);
        self->V122(time);
        fn_801C4A18(self, time);
    }
}

// 0x801D3034 (104 bytes)
int fn_801D3034(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80284988) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D309C (64 bytes)
int fn_801D309C() {
    return lbl_80284A6C[x_rand2(0, 2)];
}

// 0x801D30DC (52 bytes)
int fn_801D30DC(Creature* self, int argument, int event) {
    int result;
    if (event != 8) {
        result = HandleMessage__6CActorFP6CActoriPCvPCv(self, argument, event);
    } else {
        fn_801D319C(self);
        result = 0;
    }
    return result;
}

// 0x801D3110 (72 bytes)
int fn_801D3110(Creature* self) {
    int mode = self->ModeId();
    int result = 1;
    if (mode != 5)
        result = fn_801C6828(self);
    return result;
}

// 0x801D3158 (68 bytes)
float fn_801D3158(Carrier* self) {
    float speed;
    if (self->ModeId() != 5)
        speed = fn_801CE144(self);
    else
        speed = self->speed;
    return speed;
}

// 0x801D319C (192 bytes)
void fn_801D319C(Creature* self) {
    self->V76(2);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Player(self), 0x40000);
    self->value1308 = self->attackTime.Pick();
}
}
