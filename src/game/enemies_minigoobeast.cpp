// Vexx (GJXP51) - MiniGooBeast: creation and modes
// Range: 0x801D469C - 0x801D4A14 (888 bytes, 6 functions)
// Built with -mps-float. Owns .rodata 0x80284D08-0x80284D28, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D469C (232 bytes)
MiniGooBeastTable* Make__13CMiniGooBeastFPCcPCcPCc(int type, int name, int file) {
    MiniGooBeastTable* self = static_cast<MiniGooBeastTable*>(ConstructGooBeast(static_cast<MiniGooBeastTable*>(operator new(sizeof(MiniGooBeastTable))), type, name, file));
    self->table = __vt__13CMiniGooBeast;
    self->lifeTime = 0.0f;
    return self;
}

// 0x801D4784 (160 bytes)
void Setup__13CMiniGooBeastFv(GooBeast* self) {
    PrepareGooBeast(self);
    sym_CCreature_SetNumberOfReincarnationsLeft(self, 0);
}

// 0x801D4824 (104 bytes)
int ParseProperty__13CMiniGooBeastFR15CTextFileParser(Creature* self, TextFileParser* parser) {
    int parsed = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__13CMiniGooBeast))
        parsed = 1;
    else if (ParseProperty__9CCreatureFR15CTextFileParser(self, parser))
        parsed = 1;
    return parsed;
}

// 0x801D488C (140 bytes)
void HandleCollisionWithPlayer__13CMiniGooBeastFR6CActorRC10CCollision(Creature* self) {
    if (self->ModeTime() > 0.1f) {
        self->dying = 1;
        SetHealth__6CActorFfii(self, 1, 1, 0.0f);
        self->V141();
    }
}

// 0x801D4918 (184 bytes)
void sym_CMiniGooBeast_HandleSpawnedActor(Creature* self, Creature* spawned) {
    ChangeAngles(spawned).y = CurrentAngles(self).y;
}

// 0x801D49D0 (68 bytes)
void sym_CMiniGooBeast_EnterDieMode(GooBeast* self) {
    if (self->spawnId == -1)
        sym_CJinxedLevel_DecreaseSpawnedGooBeastCount(self->level);
    EnterDieMode__9CCreatureFv(self);
}
}
