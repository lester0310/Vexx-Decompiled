#ifndef GAME_ENEMIES_CONTACT_HPP
#define GAME_ENEMIES_CONTACT_HPP
// ActorContact of a creature with the player and with other actors (0x801C8368 - 0x801C9414).
//
// INFERRED: the names come from what the code does with the fields.
#include "game/enemies_creature_base.hpp"

struct Surface {
    char pad0[24];
    int flags;                      // 24
    float damage;                   // 28
};
struct ActorContact {
    char pad0[36];
    Vec3 normal;                    // 36
    char pad48[20];
    Vec3 motion;                    // 68
    Surface* surface;               // 80
    int word84;
    int part88, part92;             // 88
};
struct AttackHit { int words[25]; };
struct PlayerActor : Creature {
    char pad1400[580];
    int attack;                     // 1980
    int attackNumber;               // 1984
    int word1988;
    int attackRecord[57];           // 1992: INFERRED
    int bounceKind;                 // 2220
    char pad2224[1152];
    int held3376;                   // 3376
};
struct Shape {
    int word0;
    float height;                   // 4
};
struct ShapedActor {
    char pad0[46];
    unsigned char solid;            // 46
    char pad47[117];
    Shape* shape;                   // 164
};
struct ActorState {
    char pad0[104];
    unsigned char now, before;      // 104
};

extern "C" {
extern void* lbl_802A7D14;
extern const Vec3 m_Forward__6CActor, m_ZeroVector__6CActor;
Vec3 BasePosition__6CActorCFv(const ActorBase*);
int IsFlinching__13CPlayerObjectFv(ActorBase*);
float DistanceFromRootToBottomOfFeet__13CPlayerObjectCFv(ActorBase*);
void SetVelocityOverride__13CPlayerObjectFRC7vector3fi(ActorBase*, const Vec3&, int, float);
void NoHeightTuningOnJump__13CPlayerObject(ActorBase*);
int IgnoreThisTarget__9CCreatureCFRC6CActor(Creature*, void*);
void HandleCollision(ActorBase*, ActorBase*, ActorContact*, void*)
    __asm__("HandleCollisionToActor__6CActorFR6CActorR10CCollisionR18CCollisionResponse");
int FindAttack__20CRecentPlayerAttacksCFR10CCollisionRC6CActorRC7vector3RC6CActor(void*, AttackHit&, ActorBase*, const Vec3&, ActorBase*);
int ChecksForCliffs__9CCreatureCFv(Creature*);
int CheckForCliff__9CCreatureFRC7vector3iiPC10CCollisionP7vector3(Creature*, const Vec3&, int, int, ActorContact*, int);
void HandleCliffAhead__9CCreatureFRC7vector3RC7vector3(Creature*, const Vec3&, const Vec3&);
}

inline bool IsSet(int settings, int mask) {
    bool set = true;
    if (!(settings & mask))
        set = false;
    return set;
}
inline bool HasNoMode(const ActorBase* self) { return self->mode == 0; }
inline int Mode(const ActorBase* self) { return HasNoMode(self) ? 0 : self->mode->id; }
inline float ModeTime(const ActorBase* self) { return self->mode ? self->mode->time : 0.0f; }
inline bool NormalizeUnit(Vec3& v) {
    float lengthSquared = v.SquaredLength();
    bool valid = lengthSquared >= 1e-25f;
    if (valid)
        v *= x_1oversqrt__Ff(lengthSquared);
    return valid;
}
inline const ShapedActor* ShapeOf(const ActorBase* actor) { return reinterpret_cast<const ShapedActor*>(actor); }
inline bool HasFlag(const ActorBase* actor, int mask) {
    bool set = true;
    if (!(actor->flags & mask))
        set = false;
    return set;
}
inline bool HasFlag68(const ActorBase* actor, int mask) {
    bool set = true;
    if (!(actor->flags68 & mask))
        set = false;
    return set;
}
inline bool Collides(const ActorBase* actor, const ActorBase* other) {
    bool set = true;
    int kinds = actor->collisionKinds;
    if (!(other->kinds & kinds))
        set = false;
    return set;
}
inline bool Avoids(const ActorBase* actor, int kinds) {
    bool set = true;
    if (!(kinds & (actor->collisionMask | actor->settings548)))
        set = false;
    return set;
}
inline bool HasShape(const ActorBase* actor) {
    bool set = true;
    if (!ShapeOf(actor)->shape)
        set = false;
    return set;
}
inline bool IsSolid(const ActorBase* actor) {
    bool solid = false;
    if (HasFlag(actor, 128) && ShapeOf(actor)->solid && HasShape(actor))
        solid = true;
    return solid;
}
inline bool CanCollide(Creature* a, Creature* b) {
    bool can = false;
    if (IsSolid(a) && IsSolid(b) && Collides(a, b) && !Avoids(b, a->kinds) && !Avoids(a, b->kinds)
        && (!HasFlag68(a, 2) || a->V30(b)) && (!HasFlag68(b, 2) || b->V30(a)))
        can = true;
    return can;
}
inline const Vec3& CurrentVelocity(const ActorBase* self) { return self->physics ? self->physics->velocity : m_ZeroVector__6CActor; }
inline int AnimationState(const ActorBase* self) {
    const ActorState* state = reinterpret_cast<const ActorState*>(self);
    return state->before | state->now;
}
inline bool IsDead(const ActorBase* actor) {
    bool dead = false;
    if (!actor->health || actor->health->points <= 0.0f)
        dead = true;
    return dead;
}
inline bool IsAbove(const ActorBase* actor, const ActorBase* other) {
    Vec3 top = BasePosition__6CActorCFv(actor);
    Vec3 otherTop = BasePosition__6CActorCFv(other);
    return top.y - otherTop.y >= 0.7f;
}
inline void SlowAlong(Vec3& velocity, const Vec3& normal, float kept) {
    float speed = Dot(velocity, normal);
    velocity += normal * (speed * kept - speed);
}
inline bool MovesOnlyAhead(const Creature* self) { return self->movesOnlyAhead; }

#endif
