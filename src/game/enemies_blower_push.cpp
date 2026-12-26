// Vexx (GJXP51) - Snuffle: blows the player away or sucks the player in
// Range: 0x801E0944 - 0x801E0D1C (984 bytes, 2 functions)
// Built with -mps-float. Owns .rodata 0x80286284-0x80286294 and .bss 0x8031ECAC-0x8031ECBC, so the constants must stay literals.
#include "game/creature_species.hpp"

// The force rises over the first 60% of the time.
inline float RisingRateFor(float time) {
    if (time > 0.0f)
        return 1.0f / (time * 0.6f);
    return 1.0f;
}

struct RisingRate {
    float value;
    RisingRate(float time) : value(RisingRateFor(time)) {}
};

// 0x801E0944 (196 bytes)
void CSnuffle::fn_801E0944(float time) {
    if (!fn_801CD7E8())
        return;
    if (Mode(this) != 16) {
        if (Mode(this) != 19 && Mode(this) != 20)
            MoveTowardsTarget(time);
        TurnTowardsTarget(time);
    }
    CCreature::Update(time);
}

// 0x801E0A08 (788 bytes)
void CSnuffle::fn_801E0A08() {
    static float radiusSquared = m_radius * m_radius;
    CCreature* player = Player(this);
    vector3 toPlayer = player->m_position;
    toPlayer -= Position();
    float distanceSquared = toPlayer.LengthSquared();
    if (m_radius == 0.0f || distanceSquared <= radiusSquared) {
        if (Absolute(fn_800D55A0(player->m_position)) < m_coneAngle) {
            float force = m_nearForce;
            if (m_radius != 0.0f) {
                float farForce = m_farForce;
                float nearForce = force;
                if (farForce != nearForce) {
                    if (farForce < nearForce)
                        force = (nearForce - farForce) * ((radiusSquared - distanceSquared) / radiusSquared) + farForce;
                    else
                        force = (farForce - force) * (distanceSquared / radiusSquared) + force;
                }
            }
            static RisingRate rate(m_blowTime);
            force = minFloat(force * ModeTime() * rate.value, force);
            vector3 push = player->m_position;
            SubtractFlat(push, Position());
            NormalizeFlat(push);
            push *= m_activeForce * force;
            player->m_movement += push;
        }
    }
}
