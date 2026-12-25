// Vexx (GJXP51) - Flink: update
// Range: 0x801E31EC - 0x801E3350 (356 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80286728-0x8028672C, so the constants must stay literals.
#include "game/enemies_ghost_guard.hpp"

extern "C" {
// 0x801E31EC (44 bytes)
void fn_801E31EC() {
    fn_801E25F4(1, 0xFFFF);
}

// 0x801E3218 (312 bytes)
void Update__10CYabuGuardFf(Creature* self, float time) {
    if (fn_801CD7E8(self)) {
        if (!self->IsDead() && Mode(self) != 5 && Mode(self) != 20 && Mode(self) != 19 && Mode(self) != 8 && Mode(self) != 7) {
            MoveTowardsTarget__9CCreatureFf(self, time);
            self->V122(time);
            self->V119();
        }
        Update__9CCreatureFf(self, time);
    }
}
}
