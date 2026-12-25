// Vexx (GJXP51) - Rex: end of the return; update of the enemy before it
// Range: 0x801DA23C - 0x801DA364 (296 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x802856B0-0x802856B4, so the constants must stay literals.
#include "game/enemies_rex.hpp"

extern "C" {
// 0x801DA23C (52 bytes)
void sym_CRex_EnterReturnMode(Creature* self) {
    if (self->hasHome)
        self->hasHome = 0;
    sym_CCreature_EnterReturnMode(self);
}

// 0x801DA270 (244 bytes)
void GuardRoom__4CRexFf(Watcher* self, float time) {
    Creature* player = Player(self);
    if (self->mustClear) {
        self->mustClear = 0;
        self->word1624 = -1;
        self->word1628 = -1;
        fillWords(self->words1640, self->words1640 + 4, -1);
    }
    if (self->active && !player->IsDead()) {
        if (self->waiting)
            self->waiting = reinterpret_cast<PlayerState*>(player)->word2124 == 0;
        ChasePlayer__4CRexFf(self, time);
    } else {
        self->waiting = 1;
        Patrol__4CRexFv(self);
    }
}
}
