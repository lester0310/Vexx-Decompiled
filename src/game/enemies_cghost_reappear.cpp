// Vexx (GJXP51) - Ghost: comes back at a free place around the player
// Range: 0x801E17C4 - 0x801E1B98 (980 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x802864E8-0x802864FC, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" const void* FADEIN_CAUSE_NAME__21_unnamed_Whisper_cpp_;

static inline void turnAround(vector3& v, float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    float turned = cosine * v.x + sine * v.z;
    v.z = cosine * v.z - sine * v.x;
    v.x = turned;
}

// 0x801E17C4 (980 bytes)
void CGhost::AdvancePatrolMode(float) {
    const float shortest = 0.0001f;
    ResetTargets();
    SetAlpha(0.0f);
    CCreature* target = Player(this);
    if (m_countdown.m_hasExpired != 0 && !(m_ignorePlayerTimeLeft > 0.0f) && HitStunLeft(target) < shortest) {
        if (IsOutsidePatrolRange(m_position))
            SetPosition(m_startPosition);
        if (!IgnoreThisTarget(*Player(this))) {
            CActor* camera = Camera__6CLevelCFi(m_level, 0);
            vector3 forward = camera->ForwardInWorld();
            float reach = m_approachDistance;
            CCreature* player = Player(this);
            CCollision collision;
            vector3 place = forward;
            place *= reach;
            if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                    m_level, collision, camera, 2, player->m_position, place, 0.1f)) {
                place = forward;
                turnAround(place, 0.7853982f);
                place *= reach;
                if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                        m_level, collision, camera, 2, player->m_position, place, 0.1f)) {
                    place = forward;
                    turnAround(place, -0.7853982f);
                    place *= reach;
                    if (FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
                            m_level, collision, camera, 2, player->m_position, place, 0.1f))
                        return;
                }
            }
            DoAlert();
            place += player->m_position;
            const vector3& start = m_startPosition;
            float highest = start.y + (m_patrolHeightIncrease * fn_801CC9C4() + m_patrolHeight);
            float lowest = start.y - (m_patrolHeightIncrease * fn_801CC9C4() + m_patrolHeight);
            if (place.y > highest)
                place.y = highest;
            if (place.y < lowest)
                place.y = lowest;
            SetPosition(place);
            m_oldParts |= kRotated;
            m_rotation.EditAngles().y += fn_800D55A0(player->m_position);
            HandleCause(6, this, FADEIN_CAUSE_NAME__21_unnamed_Whisper_cpp_);
        }
    }
}
