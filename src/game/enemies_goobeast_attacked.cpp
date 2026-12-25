// Vexx (GJXP51) - GooBeast: attack from the player
// Range: 0x801D3F34 - 0x801D40BC (392 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80284C18-0x80284C1C, so the constants must stay literals.
#include "game/enemies_goobeast.hpp"

extern "C" {
// 0x801D3F34 (392 bytes)
// A deadly attack: two small ones come out of it, but only one when there are many in the level.
void sym_CGooBeast_HandleAttackFromPlayer(GooBeast* self, int a, int b, float* damage) {
    HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(self, a, b, damage);
    if (self->HealthPoints() - *damage <= 0.0f) {
        Level* level = self->level;
        if (sym_CJinxedLevel_NumberOfSpawnedGooBeasts(level) <= 4) {
            if (self->spawnId == -1) {
                SetTrackingId__6CActorFPCv(self, -1);
                self->V13(6, self, lbl_802A7DC8);
                self->V13(6, self, lbl_802A7DC8);
            } else {
                SetTrackingId__6CActorFPCv(self, -2);
                self->V13(6, self, lbl_802A7DC8);
                SetTrackingId__6CActorFPCv(self, -1);
                self->V13(6, self, lbl_802A7DC8);
            }
            SetTrackingId__6CActorFPCv(self, self->spawnId);
            sym_CJinxedLevel_IncreaseSpawnedGooBeastCount(level);
        } else {
            self->V13(6, self, lbl_802A7DC8);
        }
    }
}
}
