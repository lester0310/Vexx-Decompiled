// Vexx (GJXP51) - Blower: pushes the player away or pulls the player near
// Range: 0x801E0A08 - 0x801E0D1C (788 bytes, 1 function)
// Built with -mps-float. Owns .rodata 0x80286284-0x80286294 and .bss 0x8031ECAC-0x8031ECBC, so the constants must stay literals.
#include "game/enemies_creature_modes.hpp"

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

// Makes the direction one unit long in the X-Z plane; false when it is too short.
inline bool NormalizeFlat(Vec3& v) {
    float lengthSquared = v.x * v.x + v.z * v.z;
    bool valid = lengthSquared >= 1e-25f;
    if (valid) {
        float scale = x_1oversqrt__Ff(lengthSquared);
        v.x *= scale;
        v.z *= scale;
    }
    return valid;
}

extern "C" {
// 0x801E0A08 (788 bytes)
void fn_801E0A08(Blower* self) {
    static float radiusSquared = self->radius * self->radius;
    Creature* player = Player__6CLevelCFi(self->level, 0);
    Vec3 toPlayer = player->position;
    toPlayer -= self->Position();
    float distanceSquared = toPlayer.SquaredLength();
    if (self->radius == 0.0f || distanceSquared <= radiusSquared) {
        if (distance(fn_800D55A0(self, player->position)) < self->coneAngle) {
            float force = self->nearForce;
            if (self->radius != 0.0f) {
                float farForce = self->farForce;
                float nearForce = force;
                if (farForce != nearForce) {
                    if (farForce < nearForce)
                        force = (nearForce - farForce) * ((radiusSquared - distanceSquared) / radiusSquared) + farForce;
                    else
                        force = (farForce - force) * (distanceSquared / radiusSquared) + force;
                }
            }
            static RisingRate rate(self->blowTime);
            force = minFloat(force * self->ModeTime() * rate.value, force);
            Vec3 push = player->position;
            push.SubtractFlat(self->Position());
            NormalizeFlat(push);
            push *= self->activeForce * force;
            player->push += push;
        }
    }
}
}
