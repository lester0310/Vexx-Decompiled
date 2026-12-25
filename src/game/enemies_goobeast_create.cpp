// Vexx (GJXP51) - GooBeast: creation and state
// Range: 0x801D4468 - 0x801D469C (564 bytes, 6 functions)
// Built with -mps-float. Owns .rodata 0x80284CD8-0x80284CF0, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D4468 (228 bytes)
GooBeastTable* Make__9CGooBeastFPCcPCcPCc(int type, int name, int file) {
    GooBeastTable* self = ConstructGooBeast(static_cast<GooBeastTable*>(operator new(sizeof(GooBeastTable))), type, name, file);
    self->table = __vt__9CGooBeast;
    return self;
}

// 0x801D454C (180 bytes)
void Update__13CBaseGooBeastFf(Creature* self, float time) {
    if (!fn_801CD7E8(self) || !Player(self))
        return;
    fn_800D6328(self, 9);
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        Update__6CActorFf(self, time);
    } else {
        MoveTowardsTarget__9CCreatureFf(self, time);
        self->V122(time);
        Update__9CCreatureFf(self, time);
    }
}

// 0x801D4600 (84 bytes)
void sym_CGooBeast_CopyStateFrom(GooBeast* self, const GooBeast* other) {
    sym_CCreature_CopyStateFrom(self, other);
    self->spawnId = other->spawnId;
    bool copied = self->spawnId == -1;
    if (copied || self->spawnId == -2)
        sym_CCreature_SetNumberOfReincarnationsLeft(self, 0);
}

// 0x801D4654 (12 bytes)
const void* ModeTable__13CMiniGooBeastCFv() {
    return m_ModeTable__13CMiniGooBeast;
}

// 0x801D4660 (12 bytes)
const void* ModeHierarchy__13CMiniGooBeastCFv() {
    return m_ModeHierarchy__13CMiniGooBeast;
}

// 0x801D466C (48 bytes)
void __dt__13CMiniGooBeastFv(GooBeastTable* self, int) {
    self->table = __vt__13CBaseGooBeast;
    __dt__9CCreatureFv(reinterpret_cast<CreatureTable*>(self));
}
}
