// Vexx (GJXP51) - Flemblossom 2: attacks when it faces the player
// Range: 0x801CFDD4 - 0x801CFEC8 (244 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802845A0-0x802845A8, so the constants must stay literals.
#include "game/creature_species.hpp"

// 0x801CFDD4 (244 bytes)
void CFlemblossom2::Update(float time) {
    if (fn_801CD7E8()) {
        float x = Player(this)->m_position.x;
        float z = Player(this)->m_position.z;
        if (Absolute(x_MinAngleDiff__Fff(fn_800D56A0(x, z), m_startAngles.y)) < m_maximumAngle) {
            TurnTowardsTarget(time);
            m_canAttackNow = TargetIsWithinAttackRange(1.0f);
        } else {
            m_canAttackNow = 0;
        }
        CCreature::Update(time);
    }
}
