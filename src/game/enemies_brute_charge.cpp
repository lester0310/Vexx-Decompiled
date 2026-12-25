// Vexx (GJXP51) - Krunk: damage and charge at the player
// Range: 0x801D6128 - 0x801D68E8 (1984 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x80285030-0x80285070 and .bss 0x8031EC1C-0x8031EC24, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" const float lbl_802831A4;  // 0.5

// 0x801D6128 (536 bytes)
void CKrunk::HandleCollisionWithPlayer(CActor& player, const CCollision& collision) {
    if (ModeId() != 5) {
        CCreature::HandleCollisionWithPlayer(player, collision);
    } else if (Attacker(player).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    } else {
        vector3 way = player.m_position;
        SubtractFlat(way, m_position);
        if (!NormalizeOnly(way))
            way.Set(1.0f, 0.0f, 0.0f);
        if (Dot(way, ForwardInWorld()) >= 0.7f) {
            BounceAndDamage(player);
            m_ignorePlayerTimeLeft = m_ignorePlayerTime.Pick();
            SetMode(12);
        }
    }
}

// 0x801D6340 (552 bytes)
void CKrunk::AdvanceApproachMode(float time) {
    m_increaseScale = 1.0f;
    if (FlatDistanceSquared(this, Player(this)) < m_approachDistance * m_approachDistance) {
        static float minimumCosine = x_cos__Ff(1.0471976f);
        vector3 forward = ForwardInWorld();
        vector3 way = Player(this)->m_position;
        way -= Position();
        NormalizeFlat(forward);
        NormalizeFlat(way);
        if (Dot(forward, way) > minimumCosine) {
            SetMode(5);
            return;
        }
    }
    CCreature::AdvanceApproachMode(time);
}

// 0x801D6568 (424 bytes)
void CKrunk::EnterAttackMode() {
    vector3 way = Player(this)->m_position;
    way -= Position();
    Normalize(way);
    const float beyond = 3.5f;
    vector3 point(way.x * beyond + Player(this)->m_position.x, Player(this)->Position().y, way.z * beyond + Player(this)->m_position.z);
    AimAt(this, point);
}

// 0x801D6710 (472 bytes)
void CKrunk::AdvanceAttackMode(float) {
    if (!IsAttackable(Player(this))) {
        SetMode(1);
        return;
    }
    m_increaseScale = 1.0f;
    if (HasReachedMoveTarget(lbl_802831A4)) {
        vector3 forward = ForwardInWorld();
        vector3 way = Player(this)->m_position;
        forward.y = 0.0f;
        SubtractFlat(way, m_position);
        float angle = AngleBetween(forward, way);
        int mode = 5;
        if (angle > 0.87266463f)
            mode = 12;
        SetMode(mode);
    }
}
