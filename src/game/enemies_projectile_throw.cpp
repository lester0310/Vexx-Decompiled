// Vexx (GJXP51) - Simple animations of an actor
// Range: 0x801CF960 - 0x801CFB68 (520 bytes, 6 functions)
// Built with -mps-float.
#include "game/creature_species.hpp"

class CSimpleAnimations;
struct AnimationPair { int m_id, m_animation; };

extern "C" {
extern const AnimationPair OverlayInfo[20];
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
            Add__17CSimpleAnimationsFiPCc(*self, OverlayInfo[i].m_id, OverlayInfo[i].m_animation);
    }
    return Start__17CSimpleAnimationsFiR16CSimpleAnimationfQ24Anim9ePlayMode(*self, animation, actor, speed, flags);
}
}
