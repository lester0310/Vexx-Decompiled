#ifndef GAME_ENEMIES_FLYMBEE_HPP
#define GAME_ENEMIES_FLYMBEE_HPP
// Shared by the units of the jumping enemy, the flymbee and the enemy that carries the player away (0x801D11C0 - 0x801D34C0).
//
// INFERRED: the names of the types and fields come from what the code does with them.
#include "game/enemies_brutes.hpp"

struct Flymbee : Creature {
    int charges;                    // 1400: charges one after the other
    float approachTime;             // 1404: negative when it does not count
    int stopped;                    // 1408
    int chargesAgain;               // 1412
};
// Takes the player to its drop point.
struct Carrier : Creature {
    Vec3 offset;                    // 1400: from the carrier to the player
    Vec3 start;                     // 1412
    float liftTime;                 // 1424: negative when it does not count
    float speed;                    // 1428
};

struct FlymbeeTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[788];
    int charges;
    float approachTime;
    int stopped;
    int chargesAgain;
};
struct TwoVectorTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[788];
    Vec3 first, second;             // 1400, 1412
};
struct CarrierTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[788];
    Vec3 offset, start;
    float liftTime, speed;
};

// The angle between the view of an actor and the direction from it to the player.
struct PlayerAngle {
    ActorPtr actor;
    float angle;                    // 12
};

class CGame;

extern "C" {
extern const int __vt__8CFlopper[], __vt__6CFlink[], __vt__8CFlymbee[];
extern char m_ModeHierarchy__8CFlopper[], m_ModeTable__8CFlopper[], m_ModeHierarchy__8CFlymbee[], m_ModeTable__8CFlymbee[], m_ModeHierarchy__6CFlink[], m_ModeTable__6CFlink[];
extern const Property MemberProperties__8CFlopper, MemberProperties__8CFlymbee, MemberProperties__6CFlink;
extern const int ApproachAnimationOverlays__21_unnamed_Flymbee_cpp_[3];
extern const int ApproachAnimationOverlays[3];
extern int lbl_8031EBD8, lbl_8031EBE0;
extern float MIN_FACING_ANGLE_COSINE__21_unnamed_Flymbee_cpp_;          // cosine of 45 degrees
extern CGame* _g_JinxedGame;

void AddPublicSetting__6CActorFQ26CActor17PublicSettingType(ActorBase*, int);
void RemovePublicSetting__6CActorFQ26CActor17PublicSettingType(ActorBase*, int);
void UseGroundInfo__6CActorFi(ActorBase*, int);
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
Vec3 BackwardInWorld__6CActorCFv(const ActorBase*);
Creature* __rf__17safe_ptrCFv(const ActorPtr*);
void __t8safe_ptr1Z6CActor(ActorPtr*);
void link__t8safe_ptr1Z6CActorP6CActor(ActorPtr*, ActorBase*);
int sym_CCreature_SetMode(Creature*, int);
int JoystickIsActive__6CActorCFv(const ActorBase*);
int HandleMessage__6CActorFP6CActoriPCvPCv(Creature*, int, int);
void BeginDangling__13CPlayerObjectFP6CActori(Creature*, Creature*, int);
int DetectPlayer__9CCreatureFv(Creature*);
void EnterStunHighMode__9CCreatureFv(Creature*);
float MovingSpeed__9CCreatureCFv(Creature*);
void ExitEvadeMode__9CCreatureFv(Creature*);
void ExitFlankMode__9CCreatureFv(Creature*);
void ExitAttackMode__9CCreatureFv(Creature*);
void ExitStunHighMode__9CCreatureFv(Creature*);
void EnterDiveMode__8CFlopperFv(FlyingEnemy*);
void AdvanceDiveMode__8CFlopperFf(FlyingEnemy*, float);
void ExitDiveMode__8CFlopperFv(Creature*);
void AdvanceJumpMode__8CFlopperFf(Creature*);
void ConstantBlend__8BlendingFR7vector3RC7vector3ff(Vec3& point, const Vec3& center, float radius, float time);

void AdvanceHoldPositionMode__8CFlopperFf(Creature*);
void __sinit_Flopper_cpp(int, int);
void EnterBumpMode__8CFlopperFv(Creature*);
void AdvanceBumpMode__8CFlopperFf(Creature*);
void ExitBumpMode__8CFlopperFv(Creature*);
void EnterLookAroundMode__8CFlopperFv(Creature*);
void AdvanceLookAroundMode__8CFlopperFf(Creature*);
void ExitLookAroundMode__8CFlopperFv(Creature*);
void EnterJumpMode__8CFlopperFv(Creature*);
void ExitJumpMode__8CFlopperFv(Creature*);
void EnterHoldPositionMode__8CFlopperFv(Creature*);
void ExitHoldPositionMode__8CFlopperFv(Creature*);
void __sinit_Flymbee_cpp(int, int);
FlymbeeTable* __ct__8CFlymbeeFPCcPCcPCc(FlymbeeTable*, int, int, int);
CarrierTable* __ct__6CFlinkFPCcPCcPCc(CarrierTable*, int, int, int);
void ReleasePlayer__6CFlinkFv(Creature*);
}

inline Creature* DropPoint(const Creature* self) {
    return self->associates ? static_cast<Creature*>(__opP6CActor__Ct8safe_ptr1Z6CActor(&self->associates->actor)) : 0;
}

inline bool IsHeld(const Creature* actor) {
    bool held = false;
    if (actor->hold && JoystickIsActive__6CActorCFv(actor))
        held = true;
    return held;
}
inline int IsSet(const ActorPtr& actor) {
    int set = 1;
    if (actor.words[2] == 0)
        set = 0;
    return set;
}
inline float ActorDistanceSquared(const ActorBase* a, const ActorBase* b) { return distanceSquared(a->Position(), b->Position()); }
inline float SquaredDistance(const Vec3& a, const Vec3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x * x + y * y + z * z;
}
inline float Mix(float from, float to, float part) { return (to - from) * part + from; }
// The speed goes a small part of the way to the speed of the current mode.
inline void EaseSpeed(Carrier* self) {
    const float rate = 0.1f;
    self->speed = Mix(self->speed, MovingSpeed__9CCreatureCFv(self), Square(rate));
}

#endif
