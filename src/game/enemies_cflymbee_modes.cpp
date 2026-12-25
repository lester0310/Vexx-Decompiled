// Vexx (GJXP51) - Flymbee and carrier: creation and modes
// Range: 0x801D2A14 - 0x801D325C (2120 bytes, 33 functions)
// Built with -mps-float. Owns .rodata 0x80284A48-0x80284A6C, so the constants must stay literals.
#include "game/enemies_flymbee.hpp"

extern "C" {
// 0x801D2A14 (92 bytes)
void fn_801D2A14(int construct, int priority) {
    if (priority == 0xFFFF && construct != 0) {
        lbl_8031EBE0 = 0;
        float& cosine = MIN_FACING_ANGLE_COSINE__21_unnamed_Flymbee_cpp_;
        cosine = x_cos__Ff(0.7853982f);
    }
}

// 0x801D2A70 (72 bytes)
void Make__8CFlymbeeFPCcPCcPCc(int type, int name, int file) {
    __ct__8CFlymbeeFPCcPCcPCc(static_cast<FlymbeeTable*>(operator new(1416)), type, name, file);
}

// 0x801D2AB8 (8 bytes)
int fn_801D2AB8() {
    return 0;
}

// 0x801D2AC0 (72 bytes)
void Make__6CFlinkFPCcPCcPCc(int type, int name, int file) {
    __ct__6CFlinkFPCcPCcPCc(static_cast<CarrierTable*>(operator new(1432)), type, name, file);
}

// 0x801D2B08 (64 bytes)
int ChooseApproachAnimationOverlay__8CFlymbeeFv() {
    return ApproachAnimationOverlays__21_unnamed_Flymbee_cpp_[x_rand2(0, 2)];
}

// 0x801D2B48 (64 bytes)
int ChooseFlankAnimationOverlay__8CFlymbeeFv() {
    return ApproachAnimationOverlays[x_rand2(0, 2)];
}

// 0x801D2B88 (12 bytes)
const char* ModeTable__8CFlymbeeCFv() {
    return m_ModeTable__8CFlymbee;
}

// 0x801D2B94 (12 bytes)
const char* ModeHierarchy__8CFlymbeeCFv() {
    return m_ModeHierarchy__8CFlymbee;
}

// 0x801D2BA0 (88 bytes)
FlymbeeTable* __ct__8CFlymbeeFPCcPCcPCc(FlymbeeTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__8CFlymbee;
    self->approachTime = -1.0f;
    self->charges = 0;
    self->stopped = 0;
    self->chargesAgain = 0;
    return self;
}

// 0x801D2BF8 (48 bytes)
void __dt__8CFlymbeeFv(CreatureTable* self) {
    self->table = __vt__8CFlymbee;
    __dt__9CCreatureFv(self);
}

// 0x801D2C28 (52 bytes)
void Setup__8CFlymbeeFv(Creature* self) {
    Setup__9CCreatureFv(self);
    self->byte943 = 0;
}

// 0x801D2C5C (116 bytes)
void Update__8CFlymbeeFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801D2CD0 (104 bytes)
int ParseProperty__8CFlymbeeFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__8CFlymbee) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D2D38 (8 bytes)
int EnterFlankOrNextBestMode__8CFlymbeeFv() {
    return 0;
}

// 0x801D2D40 (72 bytes)
int EnterApproachOrNextBestMode__8CFlymbeeFv(Creature* self) {
    int mode = self->ModeId();
    int result = 0;
    if (mode != 7)
        result = EnterApproachOrNextBestMode__9CCreatureFv(self);
    return result;
}

// 0x801D2D88 (4 bytes)
void EnterModeAfterCollisionWithPlayer__8CFlymbeeFR6CActor() {
}

// 0x801D2D8C (72 bytes)
void SetMode__8CFlymbeeFi(Flymbee* self, int mode) {
    if (mode != 0) {
        if (mode == 7)
            self->charges++;
        else
            self->charges = 0;
    }
    sym_CCreature_SetMode(self, mode);
}

// 0x801D2DD4 (72 bytes)
void EnterApproachMode__8CFlymbeeFv(Flymbee* self) {
    int next = self->mode ? self->mode->words[0] : 0;
    if (next == 7)
        self->approachTime = 0.0f;
    EnterApproachMode__9CCreatureFv(self);
}

// 0x801D2E1C (48 bytes)
void sym_CFlymbee_ExitApproachMode(Flymbee* self) {
    self->approachTime = -1.0f;
    sym_CCreature_ExitApproachMode(self);
}

// 0x801D2E4C (52 bytes)
void ExitFlankMode__8CFlymbeeFv(Flymbee* self) {
    ExitFlankMode__9CCreatureFv(self);
    self->chargesAgain = 0;
}

// 0x801D2E80 (40 bytes)
void ExitEvadeMode__8CFlymbeeFv(Flymbee* self) {
    self->stopped = 0;
    ExitEvadeMode__9CCreatureFv(self);
}

// 0x801D2EA8 (12 bytes)
const char* ModeTable__6CFlinkCFv() {
    return m_ModeTable__6CFlink;
}

// 0x801D2EB4 (12 bytes)
const char* ModeHierarchy__6CFlinkCFv() {
    return m_ModeHierarchy__6CFlink;
}

// 0x801D2EC0 (116 bytes)
CarrierTable* __ct__6CFlinkFPCcPCcPCc(CarrierTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__6CFlink;
    self->offset.Set(0.0f, 0.0f, 0.0f);
    self->start.Set(0.0f, 0.0f, 0.0f);
    self->liftTime = -1.0f;
    self->speed = 0.0f;
    return self;
}

// 0x801D2F34 (48 bytes)
void __dt__6CFlinkFv(CreatureTable* self) {
    self->table = __vt__6CFlink;
    __dt__9CCreatureFv(self);
}

// 0x801D2F64 (52 bytes)
void Setup__6CFlinkFv(Creature* self) {
    Setup__9CCreatureFv(self);
    self->byte943 = 0;
}

// 0x801D2F98 (156 bytes)
void Update__6CFlinkFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (self->ModeId() != 5)
            self->bodyScale = 0.0f;
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801D3034 (104 bytes)
int ParseProperty__6CFlinkFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__6CFlink) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D309C (64 bytes)
int ChooseApproachAnimationOverlay__6CFlinkFv() {
    return ApproachAnimationOverlays__21_unnamed_Flymbee_cpp_[x_rand2(0, 2)];
}

// 0x801D30DC (52 bytes)
int HandleMessage__6CFlinkFP6CActoriPCvPCv(Creature* self, int argument, int event) {
    int result;
    if (event != 8) {
        result = HandleMessage__6CActorFP6CActoriPCvPCv(self, argument, event);
    } else {
        ReleasePlayer__6CFlinkFv(self);
        result = 0;
    }
    return result;
}

// 0x801D3110 (72 bytes)
int DetectPlayer__6CFlinkFv(Creature* self) {
    int mode = self->ModeId();
    int result = 1;
    if (mode != 5)
        result = DetectPlayer__9CCreatureFv(self);
    return result;
}

// 0x801D3158 (68 bytes)
float MovingSpeed__6CFlinkCFv(Carrier* self) {
    float speed;
    if (self->ModeId() != 5)
        speed = MovingSpeed__9CCreatureCFv(self);
    else
        speed = self->speed;
    return speed;
}

// 0x801D319C (192 bytes)
void ReleasePlayer__6CFlinkFv(Creature* self) {
    self->V76(2);
    AddPublicSetting__6CActorFQ26CActor17PublicSettingType(Player(self), 0x40000);
    self->value1308 = self->attackTime.Pick();
}
}
