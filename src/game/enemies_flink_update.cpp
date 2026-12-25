// Vexx (GJXP51) - Yabu guard: update
// Range: 0x801E31EC - 0x801E3350 (356 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80286728-0x8028672C, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
void fn_801E25F4(int initialize, unsigned short priority);

// 0x801E31EC (44 bytes)
void fn_801E31EC() {
    fn_801E25F4(1, 0xFFFF);
}
}

// 0x801E3218 (312 bytes)
void CYabuGuard::Update(float time) {
    if (fn_801CD7E8()) {
        if (!IsDead(this) && Mode(this) != 5 && Mode(this) != 20 && Mode(this) != 19 && Mode(this) != 8 && Mode(this) != 7) {
            MoveTowardsTarget(time);
            TurnTowardsTarget(time);
            DetectPlayerAttack();
        }
        CCreature::Update(time);
    }
}
