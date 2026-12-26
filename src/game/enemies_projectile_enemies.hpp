#ifndef GAME_ENEMIES_PROJECTILE_ENEMIES_HPP
#define GAME_ENEMIES_PROJECTILE_ENEMIES_HPP
// Shared by the units of the spitting, jumping and flying enemies (0x801CF960 - 0x801D11C0).
//
// INFERRED: the names of the types and fields come from what the code does with them.
#include "game/enemies_ghost_guard.hpp"

// Attacks when it faces the player well enough.
struct FacingEnemy : Creature {
    float maximumAngle;             // 1400
    int attacks;                    // 1404
};

// Flies along a curve and leans into it.
struct FlyingEnemy : Creature {
    Vec3 lastVelocity;              // 1400
    Vec3 velocity;                  // 1412
};

struct FacingTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[335];
    unsigned char fixedSpeeds;      // 947
    char pad948[452];
    float maximumAngle;             // 1400
    int attacks;                    // 1404
};

typedef Creature Projectile;

struct Contact {
    int words[5];
    int touching;                   // 20
    int words24[7];
    ActorPtr actor;                 // 52
};
struct Contacts { int words[3]; Contact* last; };

struct CSimpleAnimations;
struct AnimationPair { int id, animation; };

extern "C" {
extern const Vec3 m_ZeroVector__6CActor;
extern const int __vt__13CFlemblossom2[], __vt__13CFlemblossom1[];
extern char m_ModeHierarchy__13CFlemblossom1[], m_ModeTable__13CFlemblossom1[], m_ModeHierarchy__13CFlemblossom2[], m_ModeTable__13CFlemblossom2[];
extern const Property MemberProperties__13CFlemblossom1, MemberProperties__13CFlemblossom2;
extern AnimationPair OverlayInfo[20];
extern void* HIT_GROUND_PARTICLE_SPAWN__21_unnamed_Flopper_cpp_;

int x_strcmp__FPCcT0(const char*, const char*);
void* __opP6CActor__Ct8safe_ptr1Z6CActor(const ActorPtr*);
void AddPhysics__6CActorFv(ActorBase*);
int FindLaunchForPath__10TrajectoryFR7vector3RC7vector3fff(Vec3* velocity, const Vec3& way, float, float, float gravity);     // did it find one?
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(Vec3* velocity, const Vec3& way, float time, float gravity);
void HandleSpawnedActor__6CActorFR6CActor(ActorBase*, ActorBase*);
float WorldYawTo__6CActorCFff(const ActorBase*, float x, float z);
void AdvanceAttackMode__9CCreatureFf(Creature*, float);
void __sinit_Creature_cpp(int, unsigned short);
void EnterDieMode__9CCreatureFv(Creature*);
CSimpleAnimations* __ct__17CSimpleAnimationsFv(void*);
void __dt__17CSimpleAnimationsFv(CSimpleAnimations*, int);
void Add__17CSimpleAnimationsFiPCc(CSimpleAnimations*, int, int);
int Start__17CSimpleAnimationsFiR16CSimpleAnimationfQ24Anim9ePlayMode(CSimpleAnimations*, int, int, float, int);
void sym_CSimpleAnimations_Reserve(CSimpleAnimations*, int);
CreatureTable* __ct__13CFlemblossom1FPCcPCcPCc(CreatureTable*, int, int, int);
}

inline const Vec3& Velocity(const ActorBase* actor) { return actor->physics ? actor->physics->velocity : m_ZeroVector__6CActor; }
inline float Gravity(const ActorBase* actor) { return actor->physics ? actor->physics->gravity : 0.0f; }
inline void SetVelocity(ActorBase* actor, const Vec3& velocity) {
    if (!actor->physics)
        AddPhysics__6CActorFv(actor);
    actor->physics->velocity = velocity;
}

inline const Contacts* ContactsOf(const Creature* self) { return reinterpret_cast<const Contacts*>(self->visibility); }
inline bool HasNoContacts(const Creature* self) { return ContactsOf(self) == 0; }
inline Contact* LastContact(const Creature* self) { return HasNoContacts(self) ? 0 : ContactsOf(self)->last; }
// Like HasNoMode() and Mode(), with an int as the result of the test.
inline int LacksMode(const Creature* self) { return self->mode == 0; }
inline int ModeNumber(const Creature* self) { return LacksMode(self) ? 0 : self->mode->id; }
inline float ModeAge(const Creature* self) { return LacksMode(self) ? 0.0f : self->mode->time; }

// Up and down angle of a direction.
inline float Pitch(const Vec3& v) {
    float flat = x_sqrt__Ff(v.x * v.x + v.z * v.z);
    return -x_atan2__Fff(v.y, flat);
}

#endif
