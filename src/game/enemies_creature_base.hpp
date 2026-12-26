#ifndef GAME_ENEMIES_CREATURE_BASE_HPP
#define GAME_ENEMIES_CREATURE_BASE_HPP
// Shared by the modes that all creatures have (0x801C9414 - 0x801CC49C).
//
// INFERRED: the names of the helpers come from what the code does with them.
#include "game/enemies_head_turn.hpp"

class CGame {
public:
    char pad0[132];
    float value132;
};

struct ListeningLevel {
    char pad0[960];
    ActorPtr listener;              // 960: INFERRED
};
struct Hit {
    float damage;
    int word4;
    ActorBase* attacker;            // 8
};
// The player as an attacker.
struct Fighter : ActorBase {
    char pad608[792];
    ActorPtr held;                  // 1400
    char pad1412[568];
    int attackKind;                 // 1980
    int attackNumber;               // 1984
};
struct Obstruction {
    char pad0[36];
    Vec3 push;                      // 36
};

extern "C" {
int dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(const void*, const void*);
extern const int ApproachTasks__22_unnamed_Creature_cpp_[], EvadeTasks__22_unnamed_Creature_cpp_[];
extern const void* const m_dynamic_cast_info__9CCreature[];
int sym_CGeneralAi_CTarget_operator(const ActorTarget*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(Level*, Collision&, ActorBase*, int, const Vec3&, const Vec3&, float);
const Vec3& YAxis__6CLevelFv();
const Matrix4& RenderMatrix__6CActorCFR7matrix4(ActorBase*, Matrix4& space);
Vec3 RightwardInWorld__6CActorCFv(const ActorBase*);
Vec3 LeftwardInWorld__6CActorCFv(const ActorBase*);
void HandleKnocked__13CPlayerObjectFv(ActorBase*);
void HandleFlinch__13CPlayerObjectFRC7vector3(ActorBase*, const Vec3&);
void HandleDeath__6CActorFv(Creature*);
void SetGravityEffect__6CActorFf(ActorBase*, float);
void SetModeTaskList__6CActorFPCPFR6CActor_i(Creature*, const int*);
float WorldYawTo__6CActorCFRC7vector3(const ActorBase*, const Vec3&);
void PlayAnyModeAnimationFrom__6CActorFi(Creature*, int);
void SetMovementTowards__6CActorFRC7vector3(ActorBase*, const Vec3&);
int IsPlayerInFuryAttackMode__13CPlayerObjectCFv(ActorBase* player);
void HandleCreatureAttacked__13CPlayerObjectFQ213CPlayerAttack16PlayerAttackTypeP9CCreaturei(ActorBase* player, int kind, Creature*, int hurt);
void HandleDamage__6CActorFR11CDamageInfoi(ActorBase*, Hit*, int);
extern int m_LatestPlayerAttack__33CLinkEventToApplyJinxAttackDamage;
int FindBestDirectionToMove__9CCreatureFR7vector3(Creature*, Vec3&);
int IsOutsidePatrolRange__9CCreatureCFRC7vector3(Creature*, const Vec3&);
void PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(Creature*, void*, float, int);
void RampUpMovementMultiplier__9CCreatureFf(Creature*, float);
void Add__22CActorList_9CCreature_FP9CCreature(ActorList*, ActorBase*);
}

inline bool HasMode(const Creature* self) {
    bool has = true;
    if (!self->mode)
        has = false;
    return has;
}
inline void SetModeFinished(Creature* self, int finished) {
    if (HasMode(self))
        self->mode->finished = finished;
}
inline bool IsKind(const ActorBase* self, int kind) {
    bool is = true;
    if (!(self->kinds & kind))
        is = false;
    return is;
}
// INFERRED: it turns back to its first direction at home.
inline bool StandsStill(const Creature* self) {
    bool stands = true;
    if (!(self->settings620 & 8))
        stands = false;
    return stands;
}
inline bool Exists(const ActorTarget& target) {
    int found = sym_CGeneralAi_CTarget_operator(&target);
    bool exists = true;
    if (!found)
        exists = false;
    return exists;
}
inline void CopyTarget(ActorTarget& to, const ActorTarget& from) {
    to.kind = from.kind;
    __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(&to.actor, &from.actor);
    to.point = from.point;
}
inline Creature* Prey(const Creature* self) { return static_cast<Creature*>(TargetActor(self->target1312)); }
inline bool IsNearHome(Creature* self) {
    bool near = false;
    if (self->range.reach656 > 0.0f && IsOutsidePatrolRange__9CCreatureCFRC7vector3(self, self->Position()))
        near = true;
    return near;
}
// Flying creatures count the height too.
inline float PlayerDistanceSquared(const Creature* self) {
    if (self->animation && self->AnimationHas(0x180))
        return ActorDistanceSquared(self, Player(self));
    return FlatDistanceSquared(self, Player(self));
}
inline void Stretch(Matrix4& m, const Vec3& scale) {
    m.M[0][0] *= scale.x;
    m.M[0][1] *= scale.x;
    m.M[0][2] *= scale.x;
    m.M[0][3] *= scale.x;
    m.M[1][0] *= scale.y;
    m.M[1][1] *= scale.y;
    m.M[1][2] *= scale.y;
    m.M[1][3] *= scale.y;
    m.M[2][0] *= scale.z;
    m.M[2][1] *= scale.z;
    m.M[2][2] *= scale.z;
    m.M[2][3] *= scale.z;
}

inline Vec3 Normalized(const Vec3& v) {
    float square = v.SquaredLength();
    if (square >= 1e-25f) {
        float scale = x_1oversqrt__Ff(square);
        return Vec3(v.x * scale, v.y * scale, v.z * scale);
    }
    return Vec3(1.0f, 0.0f, 0.0f);
}

inline float PickAround(float base, float spread) {
    float value = base;
    if (spread > 0.0f) {
        value += x_frand__Fff(-spread, spread);
        value = maxFloat(value, 0.0f);
    }
    return value;
}
inline void SetLength(Vec3& v, float wanted) {
    float length = Length(v);
    v *= length > 0.0f ? wanted / length : 0.0f;
}
inline bool IsCreature(Creature* actor) {
    const void* const* type = reinterpret_cast<const void* const*>(actor->V1());
    const void* const* wanted = m_dynamic_cast_info__9CCreature;
    bool is = false;
    if (wanted == type || (type && dynamic_cast_type_is_in_hierarchy__6CActorFPCQ26CActor22dynamic_cast_info_typePCQ26CActor22dynamic_cast_info_type(wanted, *type)))
        is = true;
    return is;
}
inline Creature* AsCreature(Creature* actor) { return actor && IsCreature(actor) ? actor : 0; }
struct FreeWay {
    Vec3 direction;
    int blocked;
    FreeWay() { direction.Set(0.0f, 0.0f, 0.0f); blocked = 0; }
};
inline void NormalizeWay(Vec3& v) {
    float square = v.SquaredLength();
    bool valid = square >= 1e-25f;
    if (valid)
        v *= x_1oversqrt__Ff(square);
}
inline bool CanBeTouched(const ActorBase* actor) { return !(actor->flags & 0x2000); }
inline bool NormalizeLevel(Vec3& v) {
    float square = v.SquaredLength();
    bool valid = square >= 1e-25f;
    if (valid)
        v *= x_1oversqrt__Ff(square);
    return valid;
}
struct Toucher : Creature {
    char pad1400[700];
    float value2100;                // 2100: cannot be touched while it is above 0
};
inline Vec3& ChangeVelocity(ActorBase* actor) {
    if (!actor->physics)
        AddPhysics__6CActorFv(actor);
    return actor->physics->velocity;
}

// A vector that an inline function returns is addressed directly on the stack, as in retail.
inline Vec3 CopyOf(const Vec3& v) { return v; }
inline void MarkHurt(Creature* self) {
    self->value936 = 0.0f;
    self->byte940 = 1;
}

inline Fighter* AsFighter(ActorBase* actor) {
    Fighter* player = 0;
    if (IsKind(actor, 8))
        player = static_cast<Fighter*>(actor);
    return player;
}

#endif
