// Vexx (GJXP51) - Simple animations of an actor; the enemy that throws a projectile
// Range: 0x801CF960 - 0x801CFDD4 (1140 bytes, 8 functions)
// Built with -mps-float. Owns .rodata 0x8028454C-0x80284578, so the constants must stay literals.
#include "game/enemies_projectile_enemies.hpp"

extern "C" {
// 0x801CF960 (76 bytes)
void ResetTargets__10CGeneralAiFv(Creature* self) {
    fn_801D3518(&self->target1312, 0);
    fn_801D3518(&self->target1368, 0);
    fn_801D3518(&self->target, 0);
}

// 0x801CF9AC (112 bytes)
bool fn_801CF9AC(const Creature* self, float radius) {
    const Vec3& position = self->position;
    const Vec3& origin = self->origin;
    Vec3 way;
    way.x = position.x - origin.x;
    way.y = position.y - origin.y;
    way.z = position.z - origin.z;
    return way.SquaredLength() <= radius * radius;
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
            Add__17CSimpleAnimationsFiPCc(*self, lbl_802A7D20[i].id, lbl_802A7D20[i].animation);
    }
    return Start__17CSimpleAnimationsFiR16CSimpleAnimationfQ24Anim9ePlayMode(*self, animation, actor, speed, flags);
}

// 0x801CFB68 (344 bytes)
void HandleSpawnedActor__13CFlemblossom1FR6CActor(Creature* self, Projectile* projectile) {
    HandleSpawnedActor__6CActorFR6CActor(self, projectile);
    if (!x_strcmp__FPCcT0(projectile->name, "flemshot")) {
        float gravity = -Gravity(projectile) * self->level->gravity;
        Vec3 way = Player(self)->position;
        way -= self->Position();
        Vec3 velocity;
        FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(&velocity, way, 0.5f, 4.0f, gravity);
        float up = velocity.y;
        FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(&velocity, way, 0.75f, gravity);
        velocity.y = up;
        if (!projectile->physics)
            AddPhysics__6CActorFv(projectile);
        projectile->physics->velocity = velocity;
    }
}

// 0x801CFCC0 (276 bytes)
int EnterAttackOrNextBestMode__13CFlemblossom1Fv(Creature* self) {
    if (TargetActor(self->target1312) && Player(self)->InvulnerableTime() < 0.0001f) {
        const float height = 5.0f;
        if (Player(self)->position.y - self->position.y < height && self->V144(1.0f)) {
            self->V76(5);
            return 1;
        }
    }
    return self->V76(1);
}
}
