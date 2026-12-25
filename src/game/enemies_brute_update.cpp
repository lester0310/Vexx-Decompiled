// Vexx (GJXP51) - Krunk: update
// Range: 0x801D603C - 0x801D6128 (236 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x8028501C-0x80285020, so the constants must stay literals.
#include "game/creature_species.hpp"

// 0x801D603C (236 bytes)
void CKrunk::Update(float time) {
    if (fn_801CD7E8()) {
        if (Mode(this) != 3 && Mode(this) != 4 && Mode(this) != 5)
            m_increaseScale = 0.0f;
        if (ModeId() != 12) {
            MoveTowardsTarget(time);
            TurnTowardsTarget(time);
        }
        CCreature::Update(time);
    }
}
