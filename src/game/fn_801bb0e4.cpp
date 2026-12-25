// Vexx (GJXP51) - Bosses: the monster Yabu chooses its next attack
// Address: 0x801BB0E4 - 0x801BB498 (size 0x3B4)
// Built with -mps-float. Owns .rodata 0x80282A6C-0x80282A80, so the constants must stay literals.
#include "game/creature_bosses.hpp"

extern "C" {
extern float MIN_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_; // squared minimum range
extern float MAX_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_; // squared maximum range
extern float MAX_STAB_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_; // squared close range
}

static inline void Stop(CActor* actor) {
    if (actor->m_physics == 0) actor->AddPhysics();
    vector3& velocity = actor->m_physics->m_velocity;
    velocity.z = 0.0f;
    velocity.y = 0.0f;
    velocity.x = 0.0f;
}

namespace Bosses {

inline int CMonsterYabu::TryRangedAttack(float maximumAngle) {
    if (m_playerAngle.Angle() < maximumAngle) {
        float distance = FlatDistanceSquaredToPlayer();
        if (MIN_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_ <= distance && distance <= MAX_SLAP_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_)
            return SetMode(21);
    }
    return 0;
}
inline int CMonsterYabu::TryCloseAttack() {
    if (m_playerAngle.Angle() < 1.0471975803375244f && FlatDistanceSquaredToPlayer() < MAX_STAB_ATTACK_DISTANCE_SQUARED__Q26Bosses18_unnamed_Yabu_cpp_)
        return SetMode(20);
    return 0;
}

void CMonsterYabu::AdvanceJumpTurnMode(float) {
    if (ModeTime() > 0.5f && Touched(this) != 0 && Touched(this)->m_material != 0) {
        Stop(this);
        TurnOnCollisionWithPlayer();
    }

    if (m_animationHasEnded == 0) {
        return;
    }

    if (m_wasInterrupted != 0) {
        m_wasInterrupted = 0;
        SetMode(26);
    } else if (m_attacksNext != 0) {
        m_attacksNext = 0;
        switch (x_rand2__Fii(0, 1)) {
        case 0:
            if (TryRangedAttack(0.39269909262657166f)) return;
            break;
        case 1:
            if (TryCloseAttack()) return;
            break;
        default:
            return;
        }
        SetMode(4);
    } else if (m_isCharging != 0) {
        if (x_rand2__Fii(0, 1) == 0) {
            if (TryRangedAttack(0.7853981852531433f)) return;
        } else {
            if (TryCloseAttack()) return;
        }
        SetMode(4);
    } else {
        SetMode(4);
    }
}

}
