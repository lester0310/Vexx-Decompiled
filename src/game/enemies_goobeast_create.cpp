// Vexx (GJXP51) - GooBeast: creation and state
// Range: 0x801D4468 - 0x801D469C (564 bytes, 6 functions)
// Built with -mps-float. Owns .rodata 0x80284CD8-0x80284CF0, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D4468 (228 bytes)
GooBeastTable* fn_801D4468(int type, int name, int file) {
    GooBeastTable* self = ConstructGooBeast(static_cast<GooBeastTable*>(operator new(sizeof(GooBeastTable))), type, name, file);
    self->table = lbl_802C56C8;
    return self;
}

// 0x801D454C (180 bytes)
void fn_801D454C(Creature* self, float time) {
    if (!fn_801CD7E8(self) || !Player(self))
        return;
    fn_800D6328(self, 9);
    if (lbl_802A7D04) {
        Update__6CActorFf(self, time);
    } else {
        fn_801C7148(self, time);
        self->V122(time);
        fn_801C4A18(self, time);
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
const void* fn_801D4654() {
    return lbl_80284C24;
}

// 0x801D4660 (12 bytes)
const void* fn_801D4660() {
    return lbl_80284C1C;
}

// 0x801D466C (48 bytes)
void fn_801D466C(GooBeastTable* self, int) {
    self->table = lbl_802C5D70;
    fn_801C3900(reinterpret_cast<CreatureTable*>(self));
}
}
