// Vexx (GJXP51) - Hulk: creation and modes
// Range: 0x801D5CC8 - 0x801D603C (884 bytes, 13 functions)
// Built with -mps-float. Owns .rodata 0x80284F60-0x80284F74, so the constants must stay literals.
#include "game/enemies_brutes.hpp"

extern "C" {
// 0x801D5CC8 (72 bytes)
void fn_801D5CC8(int type, int name, int file) {
    __ct__5CHulkFPCcPCcPCc(static_cast<BruteTable*>(operator new(1408)), type, name, file);
}

// 0x801D5D10 (12 bytes)
const char* ModeTable__5CHulkCFv() {
    return lbl_80284EE8;
}

// 0x801D5D1C (12 bytes)
const char* ModeHierarchy__5CHulkCFv() {
    return lbl_80284EE0;
}

// 0x801D5D28 (72 bytes)
BruteTable* __ct__5CHulkFPCcPCcPCc(BruteTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = lbl_802C6AC0;
    self->value924 = 0.2f;
    return self;
}

// 0x801D5D70 (48 bytes)
void __dt__5CHulkFv(CreatureTable* self) {
    self->table = lbl_802C6AC0;
    __dt__9CCreatureFv(self);
}

// 0x801D5DA0 (64 bytes)
int ChooseEvadeAnimationOverlay__5CHulkFv() {
    return lbl_80284F74[x_rand2(0, 2)];
}

// 0x801D5DE0 (144 bytes)
void Update__5CHulkFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (self->ModeId() != 8) {
            MoveTowardsTarget__9CCreatureFf(self, time);
            self->V122(time);
        }
        Update__9CCreatureFf(self, time);
    }
}

// 0x801D5E70 (104 bytes)
int ParseProperty__5CHulkFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_80284F08) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D5ED8 (8 bytes)
int BounceAndDamagePlayerOnCollision__5CHulkCFv() {
    return 0;
}

// 0x801D5EE0 (160 bytes)
int EnterApproachOrNextBestMode__5CHulkFv(Creature* self) {
    Creature* player = Player(self);
    if (!IgnoreThisTarget__9CCreatureCFRC6CActor(self, player) && player->InvulnerableTime() < 0.0001f)
        return EnterApproachOrNextBestMode__9CCreatureFv(self);
    return self->V76(2);
}

// 0x801D5F80 (48 bytes)
void EnterApproachMode__5CHulkFv(Brute* self) {
    self->walkSpeed = 0.1f;
    EnterApproachMode__9CCreatureFv(self);
}

// 0x801D5FB0 (72 bytes)
void sym_CHulk_ExitApproachMode(Brute* self) {
    self->walkSpeed = 1.0f;
    sym_CActor_SetAnimationMultiplier(self, 1, 1.0f);
    sym_CCreature_ExitApproachMode(self);
}

// 0x801D5FF8 (68 bytes)
void AdvanceStunnedMode__5CHulkFf(Creature* self) {
    if (self->animationDone)
        self->V103();
}
}
