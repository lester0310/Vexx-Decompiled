// Vexx (GJXP51) - Flopper: damage, choice of the attack, dive along a curve; Flemblossom 2: dies
// Range: 0x801D05E8 - 0x801D11C0 (3032 bytes, 7 functions)
// Built with -mps-float. Owns .rodata 0x802847C8-0x80284820 and .bss 0x8031EBB4-0x8031EBCC, so the constants must stay literals.
#include "game/creature_species.hpp"

extern "C" {
extern const void* HIT_GROUND_PARTICLE_SPAWN__21_unnamed_Flopper_cpp_;
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3* velocity, const vector3& way, float time, float gravity);
}

// 0x801D05E8 (48 bytes)
void CFlemblossom2::EnterDieMode() {
    m_alsoIgnores |= 8;
    CCreature::EnterDieMode();
}

// 0x801D0618 (232 bytes)
void CFlopper::HandleCollisionWithPlayer(CActor& player, const CCollision&) {
    if (Attacker(player).m_bounceKind == 2) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    } else {
        const float shortest = 0.15f;
        if (ModeNumber(this) == 19) {
            m_playerBounceUpScale = 0.0f;
            m_playerBounceBackScale = 0.0f;
            BounceAndDamage(player);
            m_playerBounceUpScale = 1.0f;
            m_playerBounceBackScale = 1.0f;
        } else if (ModeNumber(this) == 20 && ModeAge(this) > shortest) {
            BounceAndDamage(player);
        }
    }
}

// 0x801D0700 (1064 bytes)
void CFlopper::AdvanceAttackMode(float) {
    CCreature* player = Player(this);
    SetTargets(player->m_position);
    unknown1192 = -1.0f;
    if (IgnoresTargetOutsideLeashRange(*player)) {
        ResetTargets();
        SetMode(15);
    } else if (!(m_ignorePlayerTimeLeft > 0.0f) && HitStunLeft(player) < 0.0001f && !IsDead(player)
        && Absolute(Position().y - player->Position().y) <= Motion()->m_attackHeight) {
        static float farthest = Motion()->m_attackReach * Motion()->m_attackReach;
        static float nearest = farthest - 0.5f;
        const float touching = 0.25f;
        const float close = 2.5f;
        float squared = DistanceSquared(Position(), player->Position());
        if (squared <= farthest) {
            if (squared >= nearest) {
                vector3 way(player->Position().x - Position().x, 0.0f, player->Position().z - Position().z);
                float turn = x_MinAngleDiff__Fff(Heading(way) + 3.1415927f, m_rotation.Angles().y);
                if (Absolute(turn) < 0.3926991f) {
                    ChangeAngles(this).y += turn;
                    SetMode(19);
                }
            } else if (squared <= touching) {
                SetMode(20);
            } else if (squared < close) {
                static float slow = Square(0.1f);
                if (Velocity(player).LengthSquared() < slow && Absolute(fn_800D5650(*Player(this))) > 1.0471976f) {
                    SetMode(2);
                    m_ignorePlayerTimeLeft = 0.5f;
                    m_enemy.fn_801D3518(Player(this));
                }
            }
        }
    }
}

// 0x801D0B28 (480 bytes)
void CFlopper::EnterDiveMode() {
    const float time = 0.75f;
    ResetTargets();
    TurnOnCollisionWithPlayer();
    SetRendered(1);
    ChangeAngles(this).x += 0.7853982f;
    vector3 way = Player(this)->m_position;
    way -= Position();
    vector3 velocity;
    FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&velocity, way, time, -Gravity(this) * GravityOf(m_level));
    SetVelocity(this, velocity);
    m_isNudged = 1;
    m_collidesWithPlayer = 0;
    m_velocity = Velocity(this);
    m_lastVelocity = m_velocity;
}

// 0x801D0D08 (540 bytes)
void CFlopper::AdvanceDiveMode(float time) {
    float turn = x_MinAngleDiff__Fff(Pitch(m_velocity), Pitch(m_lastVelocity));
    if (Absolute(turn) > 0.17453292f)
        turn = StepTowards(0.0f, turn, time);
    ChangeAngles(this).x -= turn;
    m_lastVelocity = m_velocity;
    m_velocity = Velocity(this);
    if (Touched(this) && Touched(this)->m_material && Touched(this)->m_actor.Get() != Player(this))
        SetMode(23);
}

// 0x801D0F24 (324 bytes)
void CFlopper::ExitDiveMode() {
    HandleCause(6, this, HIT_GROUND_PARTICLE_SPAWN__21_unnamed_Flopper_cpp_);
    ChangeAngles(this).Set(0.0f, 0.0f, 0.0f);
    m_ignorePlayerTimeLeft = m_ignorePlayerTime.Pick();
    m_collidesWithPlayer = 1;
    SetRendered(0);
    TurnOffCollisionWithPlayer(0.0f);
}

// 0x801D1068 (344 bytes)
void CFlopper::AdvanceJumpMode(float) {
    const float shortest = 0.2f;
    if (ModeTime() > shortest && Touched(this) && Touched(this)->m_material
        && Touched(this)->m_actor.Get() != Player(this)) {
        HandleCause(6, this, HIT_GROUND_PARTICLE_SPAWN__21_unnamed_Flopper_cpp_);
        SetMode(23);
    } else if (m_animationHasEnded) {
        HandleCause(6, this, HIT_GROUND_PARTICLE_SPAWN__21_unnamed_Flopper_cpp_);
        SetMode(23);
    }
}
