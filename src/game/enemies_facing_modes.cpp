// Vexx (GJXP51) - Enemy that attacks when it faces the player: creation and modes
// Range: 0x801D0268 - 0x801D05E8 (896 bytes, 11 functions)
// Built with -mps-float. Owns .rodata 0x80284614-0x8028462C, so the constants must stay literals.
#include "game/enemies_projectile_enemies.hpp"

extern "C" {
// 0x801D0268 (48 bytes)
void fn_801D0268(Creature* self) {
    self->settings548 |= 8;
    fn_801CF280(self);
}

// 0x801D0298 (12 bytes)
const char* fn_801D0298() {
    return lbl_80284580;
}

// 0x801D02A4 (12 bytes)
const char* fn_801D02A4() {
    return lbl_80284578;
}

// 0x801D02B0 (48 bytes)
void fn_801D02B0(CreatureTable* self) {
    self->table = lbl_802C2ED8;
    fn_801C3900(self);
}

// 0x801D02E0 (120 bytes)
FacingTable* fn_801D02E0(int type, int name, int file) {
    FacingTable* enemy = static_cast<FacingTable*>(operator new(1408));
    fn_801C3840(reinterpret_cast<CreatureTable*>(enemy), type, name, file);
    enemy->table = lbl_802C2ED8;
    enemy->attacks = 0;
    enemy->maximumAngle = 0.0f;
    enemy->fixedSpeeds = 1;
    return enemy;
}

// 0x801D0358 (64 bytes)
void fn_801D0358(FacingEnemy* self) {
    fn_801C3A0C(self);
    self->maximumAngle *= 0.5f;
}

// 0x801D0398 (104 bytes)
int fn_801D0398(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &lbl_802845B0) != 0)
        parsed = 1;
    else if (fn_801CDF4C(self, parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801D0400 (136 bytes)
int fn_801D0400(Creature* self) {
    if (Player(self)->InvulnerableTime() < 0.0001f)
        return self->V76(5);
    return self->V76(1);
}

// 0x801D0488 (176 bytes)
void fn_801D0488(FacingEnemy* self, float time) {
    if (Player(self)->InvulnerableTime() > 0.0001f) {
        self->V76(1);
        return;
    }
    if (self->attacks == 0 && self->animationDone)
        self->V76(1);
    else
        fn_801CB4E0(self, time);
}

// 0x801D0538 (100 bytes)
int fn_801D0538(Creature* self) {
    int result = self->V106();
    if (!result)
        result = self->V76(1);
    return result;
}

// 0x801D059C (76 bytes)
int fn_801D059C(FacingEnemy* self) {
    int result;
    if (self->attacks == 0)
        result = 0;
    else
        result = self->V132();
    return result;
}
}
