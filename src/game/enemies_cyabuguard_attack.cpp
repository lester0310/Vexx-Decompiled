// Vexx (GJXP51) - Yabu guard: reacts to attacks and attacks the player
// Range: 0x801E3350 - 0x801E3794 (1092 bytes, 3 functions)
// Built with -mps-float. Owns .rodata 0x80286768-0x8028678C and .bss 0x8031ECCC-0x8031ECD4, so the constants must stay literals.
#include "game/creature_species.hpp"

static inline int KindBit(int kind) { return 1 << (kind - 1); }

// 0x801E3350 (396 bytes)
void CYabuGuard::DetectPlayerAttack() {
    CCreature* player = Player(this);
    if (Attacker(*player).m_attackKind && Mode(this) != 5 && Mode(this) != 20 && Mode(this) != 7 && Mode(this) != 11) {
        const float reachSquared = Square(4.0f);
        int number = Attacker(*player).m_attackNumber;
        if (number != m_seenAttack && (m_evadedAttacks == 0 || (KindBit(Attacker(*player).m_attackKind) & m_evadedAttacks))
            && FlatDistanceSquared(m_position, player->m_position) <= reachSquared
            && Absolute(fn_800D5650(*player)) <= 1.3962634f) {
            m_seenAttack = number;
            SetTargets(player);
            SetMode(0);
            SetMode(6);
        }
    }
}

// 0x801E34DC (448 bytes)
int CYabuGuard::TargetIsWithinAttackRange(float factor) const {
    static float minimumCosine = x_cos__Ff(0.5235988f);
    vector3 toPlayer = Player(this)->m_position;
    toPlayer -= Position();
    vector3 forward = ForwardInWorld();
    NormalizeFlat(toPlayer);
    NormalizeFlat(forward);
    if (Dot(forward, toPlayer) > minimumCosine)
        return CCreature::TargetIsWithinAttackRange(factor);
    return 0;
}

// 0x801E369C (248 bytes)
void CYabuGuard::EnterEvadeMode() {
    CCreature* player = Player(this);
    StartCountdown(m_evadeTime.Pick());
    m_enemy.fn_801D3518(player);
    m_turnTarget.fn_801D3518(player);
    m_moveTarget.fn_801D3518(0);
    m_increaseScale = 1.0f;
}
