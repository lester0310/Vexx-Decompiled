#ifndef GAME_ENEMIES_REX_HPP
#define GAME_ENEMIES_REX_HPP
// Shared by the units of the Rex, the enemy that jumps on the player from a distance, and its two variants (0x801DA23C - 0x801DC458).
//
// INFERRED: the names of the types and fields come from what the code does with them. The class name CRex is suggested by the PS2 version.
#include "game/enemies_flymbee.hpp"

// Jumps along a curve and leans into it.
struct Rex : FlyingEnemy {
    Creature* prey;                 // 1424
    int climbs;                     // 1428: jumps to its own height when the player is much higher or lower
    int hidden;                     // 1432: the third variant only; INFERRED
};

// The table pointer as a plain field, for the functions that set it.
struct RexTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[332];
    unsigned char byte944;          // 944
    char pad945[247];
    float value1192;                // 1192
    char pad1196[204];
    Vec3 lastVelocity, velocity;    // 1400, 1412
    Creature* prey;                 // 1424
    int climbs;                     // 1428
    int hidden;                     // 1432
    int word1436;
};

// An enemy of the unit before; its last function is here.
struct Watcher : Creature {
    char pad1400[224];
    int word1624, word1628;         // 1624
    char pad1632[8];
    int words1640[4];               // 1640
    char pad1656[32];
    unsigned char mustClear;        // 1688
    char pad1689[3];
    unsigned char active;           // 1692
    unsigned char waiting;          // 1693
};

struct PlayerState {
    char pad0[2124];
    int word2124;                   // 2124
};

extern "C" {
extern const int __vt__12CShadowCreep[], __vt__13CShadowWraith[], __vt__17CBaseShadowWraith[];
extern char m_ModeHierarchy__17CBaseShadowWraith[], m_ModeTable__17CBaseShadowWraith[], m_ModeHierarchy__13CShadowWraith[], m_ModeTable__13CShadowWraith[], m_ModeHierarchy__12CShadowCreep[], m_ModeTable__12CShadowCreep[];
extern const Property MemberProperties__17CBaseShadowWraith, MemberProperties__13CShadowWraith, MemberProperties__12CShadowCreep;
extern int lbl_8031EC88;
extern float HIDE_DISTANCE_SQRD__25_unnamed_ShadowCreep_cpp_, REAPPEAR_DISTANCE_SQRD__25_unnamed_ShadowCreep_cpp_;    // squares of 5 and 6

void fillWords(int* begin, int* end, const int& value) __asm__("fn_80255410");
void sym_CCreature_EnterReturnMode(Creature*);
int DetermineCollisionStatus__6CActorFRC6CActorRC6CActorRC10CCollision(Creature*, Creature*, DamageInfo*, int);
float AnimationMultiplier__6CActorCFv(const ActorBase*);
int TurnTowardsTarget__9CCreatureFf(Creature*);
int fn_801C9B84(Creature*);
void TargetPlayer__9CCreatureFP6CActor(int, int);
void AdvanceStunnedMode__9CCreatureFf(Creature*);
void Patrol__4CRexFv(Watcher*);
void ChasePlayer__4CRexFf(Watcher*, float);
void fn_801D9D84(int, int);
int AttemptToAttackActor__17CBaseShadowWraithFP6CActor(Rex*, Creature*);
void AdvanceHideMode__12CShadowCreepFf(Rex*);
int PlayerHasBackTurned__12CShadowCreepCFv(Rex*);
void EnterSinkMode__12CShadowCreepFv(Rex*);
void AdvanceSinkMode__12CShadowCreepFf(Rex*);
void ExitSinkMode__12CShadowCreepFv();
void EnterIdleSinkMode__12CShadowCreepFv();
void AdvanceIdleSinkMode__12CShadowCreepFf(Rex*);
void ExitIdleSinkMode__12CShadowCreepFv();
void EnterHideMode__12CShadowCreepFv(Rex*);
void ExitHideMode__12CShadowCreepFv(Rex*);
int ShouldHide__12CShadowCreepCFv(Rex*);
int ShouldApproachPlayer__12CShadowCreepFv(Rex*);
void EnterRise1Mode__12CShadowCreepFv();
void AdvanceRise1Mode__12CShadowCreepFf(Rex*);
void ExitRise1Mode__12CShadowCreepFv();
void EnterRise2Mode__12CShadowCreepFv();
void AdvanceRise2Mode__12CShadowCreepFf(Rex*);
void ExitRise2Mode__12CShadowCreepFv();
}

// INFERRED: what the flag in settings620 means.
inline bool HasTurnSetting(const Creature* self) {
    bool set = true;
    if (!(self->settings620 & 0x40))
        set = false;
    return set;
}
inline bool IsStrike(const DamageInfo* damage) {
    bool strike = true;
    if (!(damage->kinds & 2))
        strike = false;
    return strike;
}

// INFERRED: what byte943 means.
inline void SetSolid(Creature* self, int solid) { self->byte943 = solid; }

inline void SetFlag(unsigned char& flag, int on) { flag = on; }
// Like Approach(), with the target as a value.
inline float StepTo(float value, float target, float step) {
    float difference = target - value;
    if (difference < -step)
        return value - step;
    if (difference > step)
        return value + step;
    return target;
}

inline RexTable* ConstructRex(RexTable* self, int type, int name, int file) {
    fn_801C3840(reinterpret_cast<CreatureTable*>(self), type, name, file);
    self->table = __vt__17CBaseShadowWraith;
    self->lastVelocity.Set(0.0f, 0.0f, 0.0f);
    self->velocity.Set(0.0f, 0.0f, 0.0f);
    self->prey = 0;
    self->climbs = 1;
    self->value1192 = -1.0f;
    SetFlag(self->byte944, 1);
    return self;
}

inline bool ParseRex(Creature* self, TextFileParser* parser) {
    bool parsed = false;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(parser, self, &MemberProperties__17CBaseShadowWraith) || ParseProperty__9CCreatureFR15CTextFileParser(self, parser))
        parsed = true;
    return parsed;
}

// Is it time to come out, or is the player near and does not look?
inline bool ShouldComeOut(Rex* self) {
    bool come = false;
    if (self->value1308 > 0.0f || (FlatDistanceSquared(self, Player(self)) < HIDE_DISTANCE_SQRD__25_unnamed_ShadowCreep_cpp_ && !PlayerHasBackTurned__12CShadowCreepCFv(self)))
        come = true;
    return come;
}

#endif
