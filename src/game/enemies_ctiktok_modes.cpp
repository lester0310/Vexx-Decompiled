// Vexx (GJXP51) - TikTok: creation, damage and modes
// Range: 0x801E1480 - 0x801E17C4 (836 bytes, 13 functions)
// Built with -mps-float. Owns .rodata 0x802863E8-0x802863F4, so the constants must stay literals.
#include "game/enemies_creature_modes.hpp"

extern "C" {
// 0x801E1480 (128 bytes)
CreatureTable* Make__7CTikTokFPCcPCcPCc(int type, int name, int file) {
    CreatureTable* enemy = static_cast<CreatureTable*>(operator new(1400));
    fn_801C3840(enemy, type, name, file);
    enemy->table = __vt__7CTikTok;
    enemy->value1192 = -1.0f;
    enemy->speedScale = 0.0f;
    enemy->byte944 = 1;
    enemy->speedRate = 0.0f;
    return enemy;
}

// 0x801E1500 (104 bytes)
int ParseProperty__7CTikTokFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__7CTikTok) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801E1568 (116 bytes)
void EnterApproachOrNextBestMode__7CTikTokFv(Creature* self) {
    if (self->ModeId() != 18)
        self->V103();
    else
        self->V76(19);
}

// 0x801E15DC (72 bytes)
void HandleAttackFromPlayer__7CTikTokFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature* self, int kind, int value, float* damage) {
    if (self->ModeId() != 12)
        *damage = 0.0f;
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, kind, value, damage);
}

// 0x801E1624 (72 bytes)
int IgnoresTargetOutsideLeashRange__7CTikTokCFRC6CActor(Creature* self) {
    if (self->ModeId() != 5)
        return IgnoresTargetOutsideLeashRange__9CCreatureCFRC6CActor(self);
    return 0;
}

// 0x801E166C (32 bytes)
void EnterIgniteMode__7CTikTokFv(Creature* self) {
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801E168C (72 bytes)
void AdvanceIgniteMode__7CTikTokFf(Creature* self) {
    if (self->animationDone)
        self->V76(5);
}

// 0x801E16D4 (4 bytes)
void ExitIgniteMode__7CTikTokFv(Creature*) {}

// 0x801E16D8 (56 bytes)
void EnterAlertOrNextBestMode__7CTikTokFv(Creature* self) {
    self->V76(19);
}

// 0x801E1710 (32 bytes)
void ExitAttackMode__7CTikTokFv(Creature* self) {
    EndFollowingParticles__6CActorFv(self);
}

// 0x801E1730 (52 bytes)
void EnterRecoverMode__7CTikTokFv(Creature* self) {
    EnterRecoverMode__9CCreatureFv(self);
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801E1764 (52 bytes)
void sym_CTikTok_ExitRecoverMode(Creature* self) {
    sym_CCreature_ExitRecoverMode();
    ResetTargets__10CGeneralAiFv(self);
}

// 0x801E1798 (44 bytes)
void fn_801E1798() {
    fn_801E13B0(1, 0xFFFF);
}
}
