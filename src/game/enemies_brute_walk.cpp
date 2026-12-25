// Vexx (GJXP51) - Hulk: walks faster and faster to the player
// Range: 0x801D59EC - 0x801D5CC8 (732 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80284F18-0x80284F38 and .bss 0x8031EC14-0x8031EC1C, so the constants must stay literals.
#include "game/creature_species.hpp"

// CActor::SetAnimationMultiplier. The shared class does not have the first number.
extern "C" void sym_CActor_SetAnimationMultiplier(CActor*, int, float);

// 0x801D59EC (448 bytes)
int CHulk::TargetIsWithinAttackRange(float factor) const {
    static float minimumCosine = x_cos__Ff(0.7853982f);
    vector3 way = Player(this)->m_position;
    way -= Position();
    vector3 forward = ForwardInWorld();
    NormalizeFlat(way);
    NormalizeFlat(forward);
    if (Dot(forward, way) > minimumCosine)
        return CCreature::TargetIsWithinAttackRange(factor);
    return 0;
}

// 0x801D5BAC (284 bytes)
void CHulk::AdvanceApproachMode(float) {
    CCreature* player = Player(this);
    if (IgnoreThisTarget(*Player(this)) && HitStunLeft(player) < 0.0001f) {
        EnterPatrolOrNextBestMode();
        return;
    }
    if (m_walkSpeed < 1.25f)
        m_walkSpeed += 0.01f;
    sym_CActor_SetAnimationMultiplier(this, 1, m_walkSpeed);
    m_increaseScale = 1.0f;
    if (TargetIsWithinAttackRange(1.0f))
        SetMode(5);
}
