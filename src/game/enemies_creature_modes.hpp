#ifndef GAME_ENEMIES_CREATURE_MODES_HPP
#define GAME_ENEMIES_CREATURE_MODES_HPP
// Shared by the units of the Sliph, blower, TikTok and ghost enemies (0x801E0134 - 0x801E1B98).
//
// INFERRED: the names of the types and fields come from what the code does with them. "Blower" is the enemy whose two modes are named
// "Suck" and "Blow" in the game's own table.
#include "game/creature.hpp"

// Pushes the player away or pulls the player near, in a cone in front of it.
struct Blower : Creature {
    float blowTime;                 // 1400
    float radius;                   // 1404
    float nearForce;                // 1408
    float farForce;                 // 1412
    float force;                    // 1416
    float activeForce;              // 1420: negative to pull
    float coneAngle;                // 1424
};

// The table pointer as a plain field, for the functions that set it.
struct CreatureTable {
    char pad0[608];
    const void* table;              // 608
    char pad612[332];
    char byte944;                   // 944
    char pad945[159];
    float speedScale;               // 1104
    float speedRate;                // 1108
    char pad1112[80];
    float value1192;                // 1192
    char pad1196[204];
    float blowTime;                 // 1400
    float radius, nearForce, farForce, force, activeForce, coneAngle;
};

int x_irand(int low, int high);

extern "C" {
extern char m_ModeTable__8CSnuffle[], m_ModeHierarchy__8CSnuffle[], m_ModeTable__7CTikTok[], m_ModeHierarchy__7CTikTok[];
extern const Property MemberProperties__8CSnuffle, MemberProperties__7CTikTok;
extern int lbl_8031ECC0;
extern const int __vt__8CSnuffle[], __vt__7CTikTok[];
extern void* FADEIN_CAUSE_NAME__21_unnamed_Whisper_cpp_;

void* __cl__Ct8safe_ptr1Z6CActor(const ActorPtr*);
ActorBase* Camera__6CLevelCFi(Level*, int);
Vec3 ForwardInWorld__6CActorCFv(const ActorBase*);
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    Level*, Collision&, ActorBase*, int, const Vec3&, const Vec3&, float);
float x_1oversqrt__Ff(float);
void SetRendered__6CActorFi(Creature*, int);
void EndFollowingParticles__6CActorFv(Creature*);
void SetPosition__6CActorFRC7vector3(Creature*, const Vec3&);
void SetHealth__6CActorFfii(Creature*, int, int, float);
float YawTo__6CActorCFRC7vector3(const ActorBase*, const Vec3&);
void SetAlpha__6CActorFf(Creature*, float);
CreatureTable* __ct__9CCreatureFPCcPCcPCc(CreatureTable*, int, int, int);
void __dt__9CCreatureFv(CreatureTable*);
void Update__9CCreatureFf(Creature*, float);
int MoveTowardsTarget__9CCreatureFf(Creature*, float);
int IsOutsidePatrolRange__9CCreatureCFRC7vector3(Creature*, const Vec3&);
int IgnoresTargetOutsideLeashRange__9CCreatureCFRC6CActor(Creature*);
int IgnoreThisTarget__9CCreatureCFRC6CActor(Creature*, void*);
void BounceThisAndPlayer__9CCreatureFR6CActor(Creature*, Creature*);
void EnterAttackMode__9CCreatureFv(Creature*);
float IncreaseScale__9CCreatureCFv(Creature*);
bool HasReachablePlayer__9CCreatureFv(Creature*);
int ParseProperty__9CCreatureFR15CTextFileParser(Creature*, TextFileParser*);
void ApplyTouchDamageToPlayer__9CCreatureFR6CActori(Creature*, Creature*, int);
void HandleAttackFromPlayer__9CCreatureFR13CPlayerObjectQ213CPlayerAttack16PlayerAttackTypeRf(Creature*, int, int, float*);
void EnterRecoverMode__9CCreatureFv(Creature*);
void ResetTargets__10CGeneralAiFv(Creature*);
void Set__Q210CGeneralAi7CTargetFP6CActor(ActorTarget*, Creature*);
void __sinit_Sliph_cpp(int, int);
void sym_CCreature_ExitRecoverMode();

void ApplySuckBlowForce__8CSnuffleFv(Blower*);
void EnterSuckMode__8CSnuffleFv(Blower*);
void AdvanceSuckMode__8CSnuffleFf(Blower*);
void ExitSuckMode__8CSnuffleFv(Blower*);
void EnterBlowMode__8CSnuffleFv(Blower*);
void AdvanceBlowMode__8CSnuffleFf(Blower*);
void ExitBlowMode__8CSnuffleFv(Blower*);
void __sinit_TikTok_cpp(int, int);
void EnterIgniteMode__7CTikTokFv(Creature*);
void AdvanceIgniteMode__7CTikTokFf(Creature*);
void ExitIgniteMode__7CTikTokFv(Creature*);

// The mode as a test in two steps: is there a mode, then which one.
inline bool HasNoMode(const Creature* self) { return self->mode == 0; }
inline int Mode(const Creature* self) { return HasNoMode(self) ? 0 : self->mode->id; }
}

#endif
