// Vexx (GJXP51) - Enemy that attacks when it faces the player: creation and modes
// Range: 0x801D0268 - 0x801D05E8 (896 bytes, 11 functions)
// Built with -mps-float. Owns .rodata 0x80284614-0x8028462C, so the constants must stay literals.
#include "game/enemies_projectile_enemies.hpp"

extern "C" {
// 0x801D0268 (48 bytes)
void EnterDieMode__13CFlemblossom1Fv(Creature* self) {
    self->settings548 |= 8;
    EnterDieMode__9CCreatureFv(self);
}

// 0x801D0298 (12 bytes)
const char* ModeTable__13CFlemblossom2CFv() {
    return lbl_80284580;
}

// 0x801D02A4 (12 bytes)
const char* ModeHierarchy__13CFlemblossom2CFv() {
    return lbl_80284578;
}

// 0x801D02B0 (48 bytes)
void __dt__13CFlemblossom2Fv(CreatureTable* self) {
    self->table = lbl_802C2ED8;
    __dt__9CCreatureFv(self);
}

// 0x801D02E0 (120 bytes)
FacingTable* Make__13CFlemblossom2FPCcPCcPCc(int type, int name, int file) {
    FacingTable* enemy = static_cast<FacingTable*>(operator new(1408));
    fn_801C3840(reinterpret_cast<CreatureTable*>(enemy), type, name, file);
    enemy->table = lbl_802C2ED8;
    enemy->attacks = 0;
    enemy->maximumAngle = 0.0f;
    enemy->fixedSpeeds = 1;
    return enemy;
}

// 0x801D0358 (64 bytes)
void Setup__13CFlemblossom2Fv(FacingEnemy* self) {
    Setup__9CCreatureFv(self);
    self->maximumAngle *= 0.5f;
}

// 0x801D0398 (104 bytes)
int ParseProperty__13CFlemblossom2FR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_802845B0) != 0)
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D0400 (136 bytes)
int DoAttack__13CFlemblossom2Fv(Creature* self) {
    if (Player(self)->InvulnerableTime() < 0.0001f)
        return self->V76(5);
    return self->V76(1);
}

// 0x801D0488 (176 bytes)
void AdvanceAttackMode__13CFlemblossom2Ff(FacingEnemy* self, float time) {
    if (Player(self)->InvulnerableTime() > 0.0001f) {
        self->V76(1);
        return;
    }
    if (self->attacks == 0 && self->animationDone)
        self->V76(1);
    else
        AdvanceAttackMode__9CCreatureFf(self, time);
}

// 0x801D0538 (100 bytes)
int EnterAlertOrNextBestMode__13CFlemblossom2Fv(Creature* self) {
    int result = self->V106();
    if (!result)
        result = self->V76(1);
    return result;
}

// 0x801D059C (76 bytes)
int EnterAttackOrNextBestMode__13CFlemblossom2Fv(FacingEnemy* self) {
    int result;
    if (self->attacks == 0)
        result = 0;
    else
        result = self->V132();
    return result;
}
}
