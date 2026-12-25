// Vexx (GJXP51) - Snicker: update and modes
// Range: 0x801E1D64 - 0x801E25F4 (2192 bytes, 4 functions)
// Built with -mps-float. Owns .rodata 0x802865A0-0x802865DC, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" const float lbl_802831A4;  // 0.5

// Can it hurt the player? It cannot while it is nearly invisible.
static inline bool IsDangerous(const CActor* actor) {
    bool dangerous = false;
    if (Mode(actor) == 5 || (Mode(actor) == 19 && actor->Alpha() > 0.4f))
        dangerous = true;
    return dangerous;
}

// 0x801E1D64 (1076 bytes)
void CSnicker::Update(float time) {
    const float maximumLean = 0.7853982f;
    if (fn_801CD7E8()) {
        if (Mode(this) == 19) {
            ChangeAngles(this).z = StepTowards(m_rotation.Angles().z, 0.0f, time * 0.61086524f);
        } else if (Mode(this) == 20 || Mode(this) == 5) {
            vector3 toTarget = m_moveTarget.Position();
            toTarget -= Position();
            float turn;
            {
                vector3 forward = ForwardInWorld();
                float heading = Heading(forward);
                turn = x_MinAngleDiff__Fff(heading, Heading(toTarget));
            }
            if (turn > 0.0f)
                turn = -turn;
            ChangeAngles(this).z = StepTowards(m_rotation.Angles().z, x_ModAngle2__Ff(m_rotation.Angles().z + turn), time * 0.08726646f);
            ChangeAngles(this).z = Clamp(m_rotation.Angles().z, -0.7853982f, maximumLean);
        }
        m_increaseScale = Mode(this) != 5 && Mode(this) != 19 ? 0.0f : 1.0f;
        MoveTowardsTarget(time);
        TurnTowardsTarget(time);
        CCreature::Update(time);
    }
}

// 0x801E2198 (164 bytes)
int CSnicker::BounceAndDamagePlayerOnCollision() const {
    bool result = false;
    if (Mode(this) == 20 || IsDangerous(this))
        result = true;
    return result;
}

// 0x801E223C (720 bytes)
void CSnicker::AdvanceAttackMode(float) {
    if (m_countdown.m_hasExpired || !(Player(this)->m_settings & 0x40000)) {
        SetMode(19);
    } else if (!m_isLunging) {
        SetTargets(Player(this));
        if (FlatDistanceSquared(this, Player(this)) < Square(2.0f)) {
            vector3 forward = ForwardInWorld();
            vector3 toPlayer = Player(this)->m_position;
            forward.y = 0.0f;
            SubtractFlat(toPlayer, Position());
            if (AngleBetween(forward, toPlayer) < 0.5235988f) {
                AimBeyondPlayer(this, 2.5f);
                m_isLunging = 1;
            }
        }
    } else if (HasReachedMoveTarget(lbl_802831A4)) {
        m_isLunging = 0;
    }
}

// 0x801E250C (232 bytes)
void CSnicker::fn_801E250C() {
    ResetTargets();
    m_ignorePlayerTimeLeft = m_ignorePlayerTime.Pick();
    ChangeAngles(this).z = 0.0f;
}
