// Vexx (GJXP51) - Simple animations of an actor; Flemblossom 1: throws a projectile
// Range: 0x801CF960 - 0x801CFDD4 (1140 bytes, 8 functions)
// Built with -mps-float. Owns .rodata 0x8028454C-0x80284578, so the constants must stay literals.
#include "game/creature_species.hpp"

class CSimpleAnimations;
struct AnimationPair { int m_id, m_animation; };

extern "C" {
extern const AnimationPair lbl_802A7D20[20];
int x_strcmp__FPCcT0(const char*, const char*);
int FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(vector3* velocity, const vector3& way, float, float, float gravity);  // did it find one?
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3* velocity, const vector3& way, float time, float gravity);
void fn_801CC948(int initialize, unsigned short priority);
CSimpleAnimations* __ct__17CSimpleAnimationsFv(void*);
void __dt__17CSimpleAnimationsFv(CSimpleAnimations*, int);
void Add__17CSimpleAnimationsFiPCc(CSimpleAnimations*, int, int);
int Start__17CSimpleAnimationsFiR16CSimpleAnimationfQ24Anim9ePlayMode(CSimpleAnimations*, int, int, float, int);
void sym_CSimpleAnimations_Reserve(CSimpleAnimations*, int);
}

// 0x801CF960 (76 bytes)
void CGeneralAi::ResetTargets() {
    Creature().m_enemy.fn_801D3518(0);
    Creature().m_turnTarget.fn_801D3518(0);
    Creature().m_moveTarget.fn_801D3518(0);
}

extern "C" {
// 0x801CF9AC (112 bytes): is it near its start?
bool fn_801CF9AC(const CCreature* self, float radius) {
    const vector3& position = self->m_position;
    const vector3& start = self->m_startPosition;
    vector3 way;
    way.x = position.x - start.x;
    way.y = position.y - start.y;
    way.z = position.z - start.z;
    return way.LengthSquared() <= radius * radius;
}

// 0x801CFA1C (44 bytes)
void fn_801CFA1C() {
    fn_801CC948(1, 0xFFFF);
}

// 0x801CFA48 (12 bytes)
CSimpleAnimations** sym_CTestPathFollower_Stop(CSimpleAnimations** self) {
    *self = 0;
    return self;
}

// 0x801CFA54 (80 bytes)
void __dt__26CCreatureAnimationOverlaysFv(CSimpleAnimations** self, int flags) {
    if (*self)
        __dt__17CSimpleAnimationsFv(*self, 3);
    if (flags & 1)
        operator delete(self);
}

// 0x801CFAA4 (196 bytes)
int Start__26CCreatureAnimationOverlaysFR16CSimpleAnimationQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(CSimpleAnimations** self, int actor, int animation, float speed, int flags) {
    if (!*self) {
        CSimpleAnimations* animations = __ct__17CSimpleAnimationsFv(operator new(32));
        if (*self)
            __dt__17CSimpleAnimationsFv(*self, 3);
        *self = animations;
        sym_CSimpleAnimations_Reserve(animations, 19);
        for (int i = 1; i <= 19; i++)
            Add__17CSimpleAnimationsFiPCc(*self, lbl_802A7D20[i].m_id, lbl_802A7D20[i].m_animation);
    }
    return Start__17CSimpleAnimationsFiR16CSimpleAnimationfQ24Anim9ePlayMode(*self, animation, actor, speed, flags);
}
}

// 0x801CFB68 (344 bytes)
void CFlemblossom1::HandleSpawnedActor(CActor& projectile) {
    CActor::HandleSpawnedActor(projectile);
    if (!x_strcmp__FPCcT0(projectile.m_name, "flemshot")) {
        float gravity = -Gravity(&projectile) * GravityOf(m_level);
        vector3 way = Player(this)->m_position;
        way -= Position();
        vector3 velocity;
        FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(&velocity, way, 0.5f, 4.0f, gravity);
        float up = velocity.y;
        FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&velocity, way, 0.75f, gravity);
        velocity.y = up;
        if (!projectile.m_physics)
            projectile.AddPhysics();
        projectile.m_physics->m_velocity = velocity;
    }
}

// 0x801CFCC0 (276 bytes)
int CFlemblossom1::EnterAttackOrNextBestMode() {
    if (m_enemy.Actor() && HitStunLeft(Player(this)) < 0.0001f) {
        const float height = 5.0f;
        if (Player(this)->m_position.y - m_position.y < height && TargetIsWithinAttackRange(1.0f)) {
            SetMode(5);
            return 1;
        }
    }
    return SetMode(1);
}
