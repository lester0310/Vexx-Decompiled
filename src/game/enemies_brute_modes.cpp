// Vexx (GJXP51) - Brute: creation and modes
// Range: 0x801D68E8 - 0x801D6DAC (1220 bytes, 16 functions)
// Built with -mps-float. Owns .rodata 0x80285098-0x802850A8, so the constants must stay literals.
#include "game/enemies_brutes.hpp"

extern "C" {
// 0x801D68E8 (40 bytes)
void fn_801D68E8(int construct, int priority) {
    if (priority != 0xFFFF)
        return;
    if (construct == 0)
        return;
    lbl_8031EC28 = 0;
}

// 0x801D6910 (12 bytes)
const char* fn_801D6910() {
    return lbl_80284FFC;
}

// 0x801D691C (12 bytes)
const char* fn_801D691C() {
    return lbl_80284FF4;
}

// 0x801D6928 (48 bytes)
void fn_801D6928(CreatureTable* self) {
    self->table = lbl_802C7168;
    __dt__9CCreatureFv(self);
}

// 0x801D6958 (92 bytes)
CreatureTable* fn_801D6958(int type, int name, int file) {
    CreatureTable* enemy = static_cast<CreatureTable*>(operator new(1400));
    fn_801C3840(enemy, type, name, file);
    enemy->table = lbl_802C7168;
    return enemy;
}

// 0x801D69B4 (64 bytes)
void fn_801D69B4(Creature* self) {
    Setup__9CCreatureFv(self);
    self->byte944 = 1;
    self->value1192 = -1.0f;
}

// 0x801D69F4 (104 bytes)
int fn_801D69F4(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80285020) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D6A5C (60 bytes)
void fn_801D6A5C(Creature* self) {
    if (self->ModeId() != 5)
        fn_801C693C(self);
}

// 0x801D6A98 (160 bytes)
int fn_801D6A98(Creature* self) {
    if (self->ModeId() == 3 || Player(self)->InvulnerableTime() != 0.0f)
        return 0;
    return self->V76(3);
}

// 0x801D6B38 (148 bytes)
int fn_801D6B38(Creature* self) {
    int result;
    if (sym_CGeneralAi_CTarget_operator(&self->target1312) == 0)
        result = self->V100();
    else if (self->ModeId() != 4)
        result = self->V76(4);
    else
        result = 0;
    return result;
}

// 0x801D6BCC (56 bytes)
void fn_801D6BCC(Creature* self) {
    self->V76(1);
}

// 0x801D6C04 (56 bytes)
void fn_801D6C04(Creature* self) {
    const float speed = 7.0f;
    EnterAlertMode__9CCreatureFv(self);
    self->speed = speed;
}

// 0x801D6C3C (108 bytes)
void fn_801D6C3C(Creature* self) {
    fn_801D3518(&self->target1368, Player(self));
    if (self->animationDone)
        self->V76(4);
}

// 0x801D6CA8 (56 bytes)
void ExitAlertMode__6CKrunkFv(Creature* self) {
    ExitAlertMode__9CCreatureFv(self);
    self->speed = 1.0f;
}

// 0x801D6CE0 (4 bytes)
void fn_801D6CE0() {
}

// 0x801D6CE4 (200 bytes)
void fn_801D6CE4(Creature* self) {
    if (self->animationDone) {
        void* target = TargetActor(self->target1312);
        if (!target || IgnoreThisTarget__9CCreatureCFRC6CActor(self, target) || !self->V120())
            self->V76(2);
        else
            self->V76(3);
    }
}
}
