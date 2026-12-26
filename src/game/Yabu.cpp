// Vexx (GJXP51) - The boss Yabu in all his forms, with the shadow wraiths and the fireballs that he makes
// Range: 0x801B5D88 - 0x801C11B0. The original file is Yabu.cpp; its name and the classes are from the PS2 build.
// Built with -mps-float. Owns .rodata 0x80281F48-0x80282E28, .data 0x802A7C38-0x802A7CF0 and .bss 0x8031EB08-0x8031EB48.
//
// The PS2 build has the functions in the order of the source file. Retail has the large ones first; the others follow in that order.
#include "game/paired_matrix.hpp"

#include "game/creature_bosses.hpp"

// INFERRED: the names
class CDamageInfo {
public:
    float m_amount;           // 0
    int unknown4[3];
    CCollision* m_collision;  // 16
};
class CHistories;
class CGame {
public:
    char unknown0[176];
    CHistories* m_histories;  // 176: the numbers that the saved game keeps
};
// The fields of the player that this file uses
class CBaseVexxAI {
public:
    void MoveTo(const vector3& point);

    char unknown0[672];
    float unknown672;
    char unknown676[72];
    float unknown748;
};
class CPlayerFields : public CActor {
public:
    char unknown616[32];
    CBaseVexxAI* m_ai;       // 648: moves the player when the user does not
    char unknown652[2104];
    ActorList m_inhibitors;  // 2756: the actors that hold the player
};

extern "C" const float lbl_80281F48 = 0.017453292f;  // from degrees to radians
extern "C" const float lbl_80281F4C = 0.0f;

// Constants of earlier files
extern "C" {
extern const float lbl_8027D4E0;  // 0, of FallAwayGameAI
extern const float lbl_802831A4;  // 0.5, of CCreature
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80281F50[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80281F7C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80281F98[] = "Filename not saved in release builds.";
extern const char lbl_80281FC0[] = "";

extern "C" {
extern const void* const __vt__Q26Bosses9CBaseYabu[];
extern const void* const __vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith[];
extern const void* const __vt__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith[];
extern const void* const __vt__Q26Bosses15CBaseNormalYabu[];
extern const void* const __vt__Q36Bosses12CNormalYabu118CYabuShadowWraith2[];
extern const void* const __vt__Q36Bosses12CNormalYabu118CYabuSmallFireball[];  // the method table of CYabuSmallFireball
extern const void* const __vt__Q26Bosses12CNormalYabu1[];
extern const void* const __vt__Q26Bosses12CMonsterYabu[];
extern const void* const __vt__Q36Bosses12CNormalYabu216CYabuBigFireball[];
extern const void* const __vt__Q26Bosses12CNormalYabu2[];
extern const CActorModeInfo m_ModeTable__Q26Bosses9CBaseYabu[];
extern const CActorModeInfo m_ModeTable__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith[];
extern const CActorModeInfo m_ModeTable__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith[];
extern const CActorModeInfo m_ModeTable__Q26Bosses15CBaseNormalYabu[];
extern const CActorModeInfo m_ModeTable__Q36Bosses12CNormalYabu118CYabuShadowWraith2[];
extern const CActorModeInfo m_ModeTable__Q26Bosses12CNormalYabu1[];
extern const CActorModeInfo m_ModeTable__Q26Bosses12CMonsterYabu[];
extern const CActorModeInfo m_ModeTable__Q26Bosses12CNormalYabu2[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;           // the modes of CCreature
extern const CActorModeInfoList m_ModeHierarchy__17CBaseShadowWraith;  // the modes of CBaseShadowWraith
extern const char GameHistory__13ResourceNames[];  // "$\Data\History\Game.hst"
extern const char ShadowWraithAtr__13ResourceNames[];  // the names of actor files
extern const char ShadowWraith2Atr__13ResourceNames[];
extern const char MonsterYabuFireballAtr__13ResourceNames[];
extern int m_AllCreaturesAreBrainDead__9CCreature;
extern CGame* _g_JinxedGame;
int x_strcmp__FPCcT0(const char*, const char*);
unsigned int FindHistoryItem__10CHistoriesCFPCcUs(const CHistories*, const char* fileName, unsigned short number);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, unsigned int item, int value, int, int, int, CLevel*);
int ContainsPoint__7CRegionCFRC7vector3(const CActor*, const vector3& point);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(const CActor*, const vector3& position);  // negative inside
void HandleCliffAhead__9CCreatureFRC7vector3RC7vector3(CCreature* self, const vector3& direction, const vector3& normal);
int IsEmptyList(const ActorList*) __asm__("safe_list_empty");
int FindHotPointIndex__14CActorTypeInfoCFPCc(const CActorTypeInfo*, const char* name);
void __dt__16CSimpleAnimationFv(CSimpleAnimation*, int);
void PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(CCreature*, int id, float speed, int playMode);
void SetHideTime__6CActorFf(CActor*, float time);
void UseGroundInfo__6CActorFi(CActor*, int);
void GetHotPoint__6CActorCFiR7matrix4(const CActor*, int number, matrix4& matrix);
void FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(vector3& velocity, const vector3& way, float time, float gravity);
int IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(const CActor* player);                // is its mode one of 38 to 40?
void fn_8019BE10(CActor* player, CActor* target);     // the player runs to the actor
void fn_8019BF50(CActor* player, CActor* target);
void InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(CActor*, int bone, const matrix4* (*function)(const matrix4*, const matrix4*, const vector3&, int, void*), void* context, int);
void ActivateOverrideBone__6CActorCFi(CActor*, int bone);  // stops the function of the bone. INFERRED
void DeactivateOverrideBone__6CActorCFi(CActor*, int bone);  // starts it. INFERRED
void fn_802256C0(CActor**);           // the next actor of the level
matrix4 multiply(const matrix4&, const matrix4&) __asm__("fn_802213BC");
matrix4& multiplyBy(matrix4*, const matrix4&) __asm__("fn_80244798");
void destroyPointer(ActorRef*, int) __asm__("_._t8safe_ptr1Z6CActor");
void destroyPillars(void*, int) __asm__("fn_80254BBC");
void destroyWraiths(void*, int) __asm__("fn_80254E9C");
void __dt__13CBossCreatureFv(CBossCreature* self, int flags);  // the destructor of CBossCreature
void __dt__17CBaseShadowWraithFv(CBaseShadowWraith* self, int flags);
void __dt__9CCreatureFv(CCreature* self, int flags);
void __dt__6CActorFv(CActor* self, int flags);
}

// x_std::make_pair
Bosses::CMonsterYabu::Range MakeRange(const float& first, const float& second) __asm__("fn_80254DE8");

// x_std::find
Bosses::CNormalYabu2::Pillar* FindPillar(Bosses::CNormalYabu2::Pillar* first, Bosses::CNormalYabu2::Pillar* last,
                                         const Bosses::CNormalYabu2::Pillar& value) __asm__("fn_80254E48");

static inline matrix4 operator*(const matrix4& a, const matrix4& b) { return multiply(a, b); }
static inline void RotateY(matrix4& matrix, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[2][0] = S;
    T.M[0][2] = -S;
    T.M[2][2] = C;
    matrix = multiply(T, matrix);
}
static inline void PreRotateZ(matrix4& matrix, float angle) {
    matrix4 T;
    float S, C;
    if (angle == 0.0f)
        return;
    x_sincos__FfRfRf(angle, S, C);
    T.Identity();
    T.M[0][0] = C;
    T.M[1][0] = -S;
    T.M[0][1] = S;
    T.M[1][1] = C;
    multiplyBy(&matrix, T);
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EB44).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace Bosses {

// The distances of the attacks, squared: 12, 12, 2.5, 6 and 10. fn_801BCA50 sets them.
// The variables stay in the data of the game, behind and between two static members (m_pCitadelRegion, m_pYabu) that need a constructor: without
// one the compiler makes a static member a common symbol, which the linker puts at the end of .bss.
extern float NEAR_DISTANCE_SQUARED;  // INFERRED: the name
extern float MIN_FIREBALL_ATTACK_DISTANCE_SQUARED;
extern float MIN_SLAP_ATTACK_DISTANCE_SQUARED;
extern float MAX_SLAP_ATTACK_DISTANCE_SQUARED;
extern float MAX_STAB_ATTACK_DISTANCE_SQUARED;

const unsigned short kYabuFight = 127;  // the item of the file Game.hst that says that the fight began. INFERRED: the name

// Small functions of this file. INFERRED: the names
inline void SetHistory(unsigned short number, int value) {
    CGame* game = _g_JinxedGame;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, GameHistory__13ResourceNames, number), value, 0, 0, 1, 0);
}
inline vector3& EditVelocity(CActor* actor) {
    if (!actor->m_physics) actor->AddPhysics();
    return actor->m_physics->m_velocity;
}
inline bool NormalizeAll(vector3& v) {
    float lengthSquared = v.LengthSquared();
    bool valid = lengthSquared >= 1e-25f;
    if (valid) v *= x_1oversqrt__Ff(lengthSquared);
    return valid;
}
inline void Divide(vector3& v, float divisor) { v *= 1.0f / divisor; }
inline float Distance(const vector3& a, const vector3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return x_sqrt__Ff(x * x + y * y + z * z);
}
inline float DistanceBetween(const CActor* a, const CActor* b) {
    vector3 way = PositionOf(a) - PositionOf(b);
    return way.LengthSquared();
}
inline CActor* TargetOf(const ActorRef& actor) { return static_cast<CActor*>(actor.m_target); }
inline Bosses::CNormalYabu2::Pillar* FindPillar(Bosses::CNormalYabu2::CPillars& pillars, const Bosses::CNormalYabu2::Pillar& value) {
    return ::FindPillar(pillars.m_first, pillars.m_last, value);
}
inline void Unlink(ActorRef& actor) {
    if (actor.m_target) {
        ActorRef* next = static_cast<ActorRef*>(actor.m_links[0]);
        ActorRef* previous = static_cast<ActorRef*>(actor.m_links[1]);
        next->m_links[1] = previous;
        previous->m_links[0] = next;
    }
}
// Turns a direction around the vertical axis.
inline void TurnFlat(vector3& v, float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    float x = cosine * v.x + sine * v.z;
    float z = cosine * v.z - sine * v.x;
    v.x = x;
    v.z = z;
}
struct CModeDetails {
    int unknown0[3];
    int m_flags;  // 12
};
inline const CModeDetails* ModeDetails(const CActor* actor) {
    return LacksMode(actor) ? 0 : static_cast<const CModeDetails*>(static_cast<const void*>(actor->m_mode->m_details));
}
inline bool KeepsHeadStill(const CModeDetails* details) {
    bool isSet = true;
    if (!(details->m_flags & 8)) isSet = false;
    return isSet;
}
inline int PreviousMode(const CActor* actor) { return actor->m_mode.Get() ? actor->m_mode->m_previous : 0; }
inline CActor* Spawned(const CActor* actor) { return actor->m_associates.Get() ? actor->m_associates->m_fingered.Get() : 0; }

// Walks over the actors of a level. INFERRED: the name
inline CActor* FirstActor(const CLevel* level) {
    const ActorList* actors = reinterpret_cast<ActorList*>(level->m_actors);
    CActor* first = 0;
    if (actors->words[2]) first = reinterpret_cast<CActor*>(actors->words[0]);
    return first;
}
struct LevelActors {
    LevelActors(CActor* first) : m_actor(first) {}
    bool HasMore() const { return m_actor != 0; }
    void operator++() { fn_802256C0(&m_actor); }
    CActor* operator*() const { return m_actor; }

    CActor* m_actor;
};
inline bool IsNamed(const CActor* actor, const char* name) { return x_strcmp__FPCcT0(actor->m_name, name) == 0; }

extern "C" const CProperty lbl_80281FC4[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses9CBaseYabu = {m_ModeTable__Q26Bosses9CBaseYabu, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses9CBaseYabu[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// 0x801B5D88: finds the points where Yabu can stand. He starts at the first one, at his own height.
void CBaseYabu::Begin() {
    // Retail aligns the .data of this file to 8 bytes, but the compiler gives this object only 4.
    static const char* POINT1 __attribute__((aligned(8))) = "ReappearPoint1";
    static const char* POINT2 = "ReappearPoint2";
    static const char* POINT3 = "ReappearPoint3";
    static const char* POINT4 = "ReappearPoint4";
    static const char* POINT5 = "ReappearPoint5";
    static const char* POINT6 = "ReappearPoint6";
    static const char* BOUNDS = "CitadelBounds";
    CCreature::Begin();
    for (LevelActors actor(FirstActor(m_level)); actor.HasMore(); ++actor) {
        if (IsNamed(*actor, POINT1)) {
            m_points[0] = PositionOf(*actor);
            vector3 position = PositionOf(*actor);
            position.y = Position().y;
            SetPosition(position);
        } else if (IsNamed(*actor, POINT2)) {
            m_points[1] = PositionOf(*actor);
        } else if (IsNamed(*actor, POINT3)) {
            m_points[2] = PositionOf(*actor);
        } else if (IsNamed(*actor, POINT4)) {
            m_point = 3;
            m_points[3] = PositionOf(*actor);
        } else if (IsNamed(*actor, POINT5)) {
            m_points[4] = PositionOf(*actor);
        } else if (IsNamed(*actor, POINT6)) {
            m_points[5] = PositionOf(*actor);
        } else if (IsNamed(*actor, BOUNDS)) {
            m_pCitadelRegion.Link(*actor);
        }
    }
}

extern "C" const CProperty lbl_8028206C[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith = {
    m_ModeTable__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith, &m_ModeHierarchy__17CBaseShadowWraith};

extern "C" const CActorModeInfo m_ModeTable__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith = {
    m_ModeTable__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith, &m_ModeHierarchy__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith};

extern "C" const CActorModeInfo m_ModeTable__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// 0x801B5FE0: a random point around the middle of the citadel
void CBaseNormalYabu::CYabuShadowWraith::PickNewPatrolTarget(const vector3*) {
    const float farthest = 0.99f;
    float distance = m_leash.m_patrolDistance + m_leash.m_patrolDistanceIncrease * fn_801CC9C4();
    distance *= x_frand__Fff(0.0f, farthest);
    vector3 point(0.0f, 0.0f, 0.0f);
    float sine, cosine;
    x_sincos__FfRfRf(x_frand__Fff(0.0f, 6.2831855f), sine, cosine);
    point.x += distance * cosine;
    point.z += distance * sine;
    point += PositionOf(m_pCitadelRegion());
    AimAt(this, point);
}

// 0x801B60E4: a hit stuns it, but it does not die here
void CBaseNormalYabu::CYabuShadowWraith::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    if (static_cast<CBaseNormalYabu*>(m_yabu())->m_wraithsCanBeHurt && !IsDead(this)) {
        if (attack == 4 || attack == 1 || attack == 2 || attack == 3 || attack == 10) {
            m_nudgeScale = 1.0f;
            m_nudgeScaleRate = 1.0f;
            SetMode(9);
            SetHealth__6CActorFfii(this, 1, 1, maxFloat(1.0f, HealthOf(this) - (m_health.Get() ? m_health->m_maximumHealth : 0.0f)));
        }
    }
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801B6234
void CBaseNormalYabu::CYabuShadowWraith::EnterPatrolMode() {
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    ResetTargets();
    PickNewPatrolTarget(0);
    SetModeLocked(this, 1);
}

// 0x801B630C
void CBaseNormalYabu::CYabuShadowWraith::AdvancePatrolMode(float) {
    if (!(m_ignorePlayerTimeLeft > 0.0f)) {
        if (HitStunLeft(Player(this)) < 0.0001f) {
            SetModeLocked(this, 0);
            SetMode(4);
            return;
        }
    }
    if (HasReachedMoveTarget(lbl_802831A4)) PickNewPatrolTarget(0);
}

// 0x801B63FC: goes back when it has left the citadel
void CBaseNormalYabu::CYabuShadowWraith::AdvanceApproachMode(float) {
    if (IsDead(Player(this))) {
        SetMode(2);
        return;
    }
    if (!AttemptToAttackActor(Player(this))) return;
    vector3 toMiddle = PositionOf(m_pCitadelRegion());
    toMiddle -= Position();
    vector3 forward = ForwardInWorld();
    toMiddle.y = 0.0f;
    forward.y = 0.0f;
    if (AngleBetween(toMiddle, forward) > 1.6580628f) {
        const float edge = -5.0f;
        if (SignedDistanceToBoundary__7CRegionCFRC7vector3(m_pCitadelRegion(), Position()) > edge) SetMode(7);
    }
}

// 0x801B6630: goes past the player, at least 30 degrees to the side
void CBaseNormalYabu::CYabuShadowWraith::EnterFlankMode() {
    const float widest = 1.3962634f, narrowest = 0.5235988f, distance = 100.0f;
    vector3 target = Player(this)->Position();
    target -= Position();
    NormalizeFlat(target);
    target *= distance;
    float angle = x_frand__Fff(-widest, widest);
    if (angle > -narrowest && angle < narrowest) angle = angle < 0.0f ? -narrowest : narrowest;
    TurnFlat(target, angle);
    target += Position();
    AimAt(this, target);
    m_collidesWithPlayer = 0;
}

// 0x801B67FC
void CBaseNormalYabu::CYabuShadowWraith::AdvanceFlankMode(float) {
    const float longest = 10.0f;
    vector3 direction = Position();
    SubtractFlat(direction, m_lastPosition);
    NormalizeOnly(direction);
    vector3 normal;
    if (fn_801C9C04(direction, 1, 1, 0, &normal)) {
        m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
        HandleCliffAhead__9CCreatureFRC7vector3RC7vector3(this, direction, normal);
        SetMode(4);
        return;
    }
    if (ModeTime() > longest) SetMode(4);
}

extern "C" const CProperty lbl_8028213C[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses15CBaseNormalYabu = {m_ModeTable__Q26Bosses15CBaseNormalYabu,
                                                                                  &m_ModeHierarchy__Q26Bosses9CBaseYabu};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses15CBaseNormalYabu[] = {
    {19, "InhibitPlayer", CBaseNormalYabu::EnterInhibitPlayer, CBaseNormalYabu::AdvanceInhibitPlayer, CBaseNormalYabu::ExitInhibitPlayer, 0, 0, 0},
    {20, "SummonWraiths", CBaseNormalYabu::EnterSummonWraiths, CBaseNormalYabu::AdvanceSummonWraiths, CBaseNormalYabu::ExitSummonWraiths, 0, 0, 0},
    {21, "Point", CBaseNormalYabu::EnterPoint, CBaseNormalYabu::AdvancePoint, CBaseNormalYabu::ExitPoint, 0, 0, 0},
    {22, "Scream", CBaseNormalYabu::EnterScream, CBaseNormalYabu::AdvanceScream, CBaseNormalYabu::ExitScream, 0, 0, 0},
    {23, "Idle2", CBaseNormalYabu::EnterIdle2, CBaseNormalYabu::AdvanceIdle2, CBaseNormalYabu::ExitIdle2, 0, 0, 0},
    {24, "Disappear", CBaseNormalYabu::EnterDisappear, CBaseNormalYabu::AdvanceDisappear, CBaseNormalYabu::ExitDisappear, 0, 0, 0},
    {25, "Reappear", CBaseNormalYabu::EnterReappear, CBaseNormalYabu::AdvanceReappear, CBaseNormalYabu::ExitReappear, 0, 0, 0},
    {26, "Victory", CBaseNormalYabu::EnterVictory, CBaseNormalYabu::AdvanceVictory, CBaseNormalYabu::ExitVictory, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern float INHIBIT_DISTANCE_SQUARED;  // 10 squared

// 0x801B6978
void CBaseNormalYabu::Update(float time) {
    if (IsDead(Player(this)) && ModeId() != 26) SetMode(26);
    for (CWraithList::Position it = m_wraiths.Begin(), end = m_wraiths.End(); it != end;) {
        CActor* wraith = CWraithList::Actor(it);
        if (!wraith) {
            it = m_wraiths.Erase(it);
        } else {
            if (*CWraithList::Info(it) >= 0.0f) {
                *CWraithList::Info(it) += time;
                if (*CWraithList::Info(it) > 1.0f) {
                    wraith->SetAnimationMultiplier(x_frand__Fff(0.5f, 1.0f), 1);
                    static_cast<CCreature*>(wraith)->EnterPatrolOrNextBestMode();
                    *CWraithList::Info(it) = -1.0f;
                }
            }
            ++it;
        }
    }
    if (Mode(this) != 19 && Mode(this) != 24 && Mode(this) != 25 && Mode(this) != 22 && Mode(this) != 26 && Mode(this) != 20 && CanInhibitPlayer()) {
        CPlayerFields* player = static_cast<CPlayerFields*>(static_cast<CActor*>(Player(this)));
        if (FlatDistanceSquared(this, Player(this)) < INHIBIT_DISTANCE_SQUARED) {
            int mode = IsEmptyList(&player->m_inhibitors) == 1 ? 19 : 24;
            SetMode(mode);
        }
    }
    if ((Mode(this) == 23 || Mode(this) == 13) && m_summonsLeft > 0 && m_wraithCount > 0) {
        if ((float)m_wraiths.Size() / (float)m_wraithCount < 0.4f) SetMode(20);
    }
    TurnTowardsTarget(time);
    CCreature::Update(time);
}

// 0x801B6D6C: the animations send these messages
void CBaseNormalYabu::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    static const char* SUMMONWRAITHS1 = "SummonWraiths1";
    static const char* SUMMONWRAITHS2 = "SummonWraiths2";
    static const char* GET_VEXX = "GetVexx";
    static const char* SUMMON_SHADOW_LEGION = "SummonShadowLegion";
    if (message) {
        if (x_strcmp__FPCcT0(message, SUMMONWRAITHS1) == 0) {
            m_wraithCount = SpawnShadowWraiths(RightwardInWorld());
            --m_summonsLeft;
        } else if (x_strcmp__FPCcT0(message, SUMMONWRAITHS2) == 0) {
            m_wraithCount += SpawnShadowWraiths(LeftwardInWorld());
        } else if (x_strcmp__FPCcT0(message, GET_VEXX) == 0) {
            m_wraithsAreSent = 1;
            StartSpawnApproachTimers();
        } else if (x_strcmp__FPCcT0(message, SUMMON_SHADOW_LEGION) == 0) {
            vector3 direction = Position();
            direction -= PositionOf(m_pCitadelRegion());
            SpawnShadowLegion(direction);
        }
    }
    CActor::HandleHey(caller, other, message, range);
}

inline int WrapPoint(int point) {
    if (point < 0) {
        point = 6 - point;
    }
    if (point > 5) {
        point -= 6;
    }
    return point;
}

// 0x801B6F00: the point that is farthest from the player, or one next to it, but not the point where Yabu is.
void CBaseNormalYabu::GetReappearPoint(vector3& point) {
    CActor* player = Player__6CLevelCFi(m_level, 0);
    vector3* points = m_points;
    const vector3* position = &m_position;
    const vector3* playerPosition = &player->m_position;
    float dy0 = points[0].y - playerPosition->y;
    float dx0 = points[0].x - playerPosition->x;
    float dz0 = points[0].z - playerPosition->z;
    float farthest = x_sqrt__Ff(dx0 * dx0 + dy0 * dy0 + dz0 * dz0);
    int target = 0;
    float by0 = points[0].y - position->y;
    float bx0 = points[0].x - position->x;
    float bz0 = points[0].z - position->z;
    float nearest = x_sqrt__Ff(bx0 * bx0 + by0 * by0 + bz0 * bz0);
    int own = 0;
    for (int i = 1; i <= 5; ++i) {
        const vector3* playerNow = &Player__6CLevelCFi(m_level, 0)->m_position;
        float distance = x_sqrt__Ff(
            (points[i].x - playerNow->x) * (points[i].x - playerNow->x) +
            (points[i].y - playerNow->y) * (points[i].y - playerNow->y) +
            (points[i].z - playerNow->z) * (points[i].z - playerNow->z));
        if (distance > farthest) {
            farthest = distance;
            target = i;
        }
        const vector3* positionNow = &m_position;
        float by = points[i].y - positionNow->y;
        float bx = points[i].x - m_position.x;
        float bz = points[i].z - positionNow->z;
        float ownDistance = x_sqrt__Ff(bx * bx + by * by + bz * bz);
        if (ownDistance < nearest) {
            nearest = ownDistance;
            own = i;
        }
    }
    target = target + x_rand2__Fii(-1, 1);
    target = WrapPoint(target);
    if (target == own) {
        target += (x_rand2__Fii(0, 1) == 0) ? -1 : 1;
        target = WrapPoint(target);
    }
    if (target == m_point) {
        if (m_summonsLeft <= 0 && m_roundsDone == m_rounds - 1) {
            int sign = (x_rand2__Fii(0, 1) == 0) ? 1 : -1;
            target += sign;
            target = WrapPoint(target);
            if (target == own) {
                if (sign > 0) {
                    target -= 2;
                } else {
                    target += 2;
                }
                target = WrapPoint(target);
            }
        }
    }
    vector3* found = m_points + target;
    point = *found;
}

// 0x801B71BC: five wraiths in a row, in front of Yabu and to the side
int CBaseNormalYabu::SpawnShadowWraiths(const vector3& direction) {
    const float nearest = 3.0f, ahead = 1.25f;
    vector3 forward = ForwardInWorld();
    NormalizeAll(forward);
    vector3 side = direction;
    NormalizeAll(side);
    SetTrackingId(this);
    for (int i = 0; i < 5; i++) {
        CYabuShadowWraith* wraith = static_cast<CYabuShadowWraith*>(SpawnActor("YabuSpawn", ShadowWraithAtr__13ResourceNames, 0, 0));
        vector3 away = side;
        away *= (float)i + nearest;
        vector3 position = Position();
        position.x += away.x;
        position.z += away.z;
        vector3& step = (forward *= ahead);
        position.x += step.x;
        position.z += step.z;
        position.y = Position().y + 0.1f;
        wraith->SetPosition(position);
        ChangeAngles(wraith).y = m_rotation.Angles().y;
        wraith->SetYabu(this, 10.0f);
        *m_wraiths.Add(wraith) = -1.0f;
    }
    return 5;
}

// 0x801B74F8: twenty wraiths in a ring around the middle of the citadel
void CBaseNormalYabu::SpawnShadowLegion(const vector3& direction) {
    SetTrackingId(this);
    for (int i = 0; i < 20; i++) {
        CYabuShadowWraith* wraith = static_cast<CYabuShadowWraith*>(SpawnActor("YabuSpawn", ShadowWraith2Atr__13ResourceNames, 0, 0));
        vector3 position = Position();
        position -= PositionOf(m_pCitadelRegion());
        NormalizeFlat(position);
        position *= x_frand__Fff(3.0f, 10.0f);
        TurnFlat(position, x_frand__Fff(0.0f, 6.2831855f));
        position += PositionOf(m_pCitadelRegion());
        position.y = Position().y + 0.1f;
        wraith->SetPosition(position);
        ChangeAngles(wraith).y = Heading(direction) + 3.1415927f;
        wraith->SetYabu(this, 100.0f);
        *m_wraiths.Add(wraith) = -1.0f;
    }
}

// Sends each wraith that still waits, after a random time.
inline void CBaseNormalYabu::SendWraiths() {
    for (CWraithList::Position it = m_wraiths.Begin(), end = m_wraiths.End(); it != end; ++it) {
        CYabuShadowWraith* wraith = static_cast<CYabuShadowWraith*>(CWraithList::Actor(it));
        if (wraith && wraith->m_waits) {
            wraith->m_waits = 0;
            *CWraithList::Info(it) = x_frand__Fff(0.0f, 1.0f);
        }
    }
}

// 0x801B77A0
void CBaseNormalYabu::EnterTauntMode() {
    StartCountdown(m_times.m_taunt.Pick());
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801B7874: sends the wraiths, also when the animation could not
void CBaseNormalYabu::ExitSummonWraithsMode() {
    if (!m_animationHasEnded) SendWraiths();
    if (m_summonsLeft == 0) {
        HandleEndOfSummonAttack();
        m_summonsLeft = -1;
    }
}

extern "C" const CProperty MemberProperties__Q36Bosses12CNormalYabu118CYabuShadowWraith2[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q36Bosses12CNormalYabu118CYabuShadowWraith2 = {
    m_ModeTable__Q36Bosses12CNormalYabu118CYabuShadowWraith2, &m_ModeHierarchy__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith};

extern "C" const CActorModeInfo m_ModeTable__Q36Bosses12CNormalYabu118CYabuShadowWraith2[] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
};

static const char* BEGIN_FADEOUT_CAUSE_NAME = "BeginFade";
static const char* SPAWN_TARGET_CURSOR = "SpawnTargetCursor";

// 0x801B7978: starts high above a random point near the player, and marks the point on the ground
// Name INFERRED (not recovered): describes what the code does.
void CNormalYabu1::CYabuSmallFireball::Begin() {
    CActor::Begin();
    const float radius = 4.5f, height = 10.0f, speed = -40.0f, shortest = 0.1f, longest = 0.65f;
    float z, x;
    x_sincos__FfRfRf(x_frand__Fff(0.0f, 6.2831855f), z, x);
    z *= x_frand__Fff(0.0f, radius);
    x *= x_frand__Fff(0.0f, radius);
    vector3 position = Player(this)->Position();
    position.y = height;
    position.x += x;
    position.z += z;
    CActor* region = m_pCitadelRegion();
    if (!ContainsPoint__7CRegionCFRC7vector3(region, position)) {
        const float distance = 16.0f;
        position -= PositionOf(region);
        NormalizeFlat(position);
        position *= distance;
        position += PositionOf(region);
        position.y = height;
    }
    SetPosition(position);
    EditVelocity(this).Set(0.0f, speed, 0.0f);
    const float ground = 0.6f;
    HandleCause(6, this, SPAWN_TARGET_CURSOR);
    position.y = ground;
    Spawned(this)->SetPosition(position);
    SetHideTime__6CActorFf(this, x_frand__Fff(shortest, longest));
}

extern "C" const CProperty MemberProperties__Q26Bosses12CNormalYabu1[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses12CNormalYabu1 = {m_ModeTable__Q26Bosses12CNormalYabu1,
                                                                               &m_ModeHierarchy__Q26Bosses15CBaseNormalYabu};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses12CNormalYabu1[] = {
    {27, "BattleIntro", CNormalYabu1::EnterBattleIntro, CNormalYabu1::AdvanceBattleIntro, CNormalYabu1::ExitBattleIntro, 0, 0, 0},
    {28, "ThrowSmall", CNormalYabu1::EnterThrowSmallFireball, CNormalYabu1::AdvanceThrowSmallFireball, CNormalYabu1::ExitThrowSmallFireball, 0, 0, 0},
    {30, "SummonWraithsToSelf", CNormalYabu1::EnterSummonWraithsToSelf, CNormalYabu1::AdvanceSummonWraithsToSelf, CNormalYabu1::ExitSummonWraithsToSelf, 0, 0, 0},
    {31, "SummonWraithsToSelf2", CNormalYabu1::EnterSummonWraithsToSelf2, CNormalYabu1::AdvanceSummonWraithsToSelf2, CNormalYabu1::ExitSummonWraithsToSelf2, 0, 0, 0},
    {29, "SummonWraiths2", CNormalYabu1::EnterSummonWraiths2, CNormalYabu1::AdvanceSummonWraiths2, CNormalYabu1::ExitSummonWraiths2, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// 0x801B7C10
CNormalYabu1::CNormalYabu1(const char* name, const char* className, const char* geometryFileName)
    : CBaseNormalYabu(name, className, geometryFileName), m_yourMom(0), m_fireballsLeft(0), m_throwsLeft(-1), m_hasThrownAll(0),
      m_throwPeriod(6.0f, 2.0f), m_defeatTime(-1.0f), m_isDefeated(0), unknown1637(0), m_fightIsInHistory(0) {
    m_rounds = 2;
    m_summonCount = 2;
}

static const char* MONSTER = "MONSTERYABU";
static const char* SECOND_YABU = "DarkYabu2";
static const char* MEDALLION = "YabuMedallion";
static const char* YOUR_MOM = "Your Mom";

// 0x801B7D4C: finds its actors
void CNormalYabu1::Begin() {
    int found = 0;
    CBaseYabu::Begin();
    for (LevelActors actor(FirstActor(m_level)); actor.HasMore(); ++actor) {
        if (IsNamed(*actor, SECOND_YABU)) {
            m_secondYabu.Link(*actor);
            found++;
            m_secondYabu->SetActive(0);
        } else if (IsNamed(*actor, MONSTER)) {
            m_monster.Link(*actor);
            found++;
            (*actor)->SetActive(0);
        } else if (IsNamed(*actor, MEDALLION)) {
            found++;
            m_medallion = *actor;
        } else if (IsNamed(*actor, YOUR_MOM)) {
            m_yourMom.Link(*actor);
            found++;
        }
        if (found == 4) break;
    }
}

// 0x801B7E9C: after its first attack, it also throws fireballs while it waits
void CNormalYabu1::Update(float time) {
    CBaseNormalYabu::Update(time);
    if ((Mode(this) == 23 || Mode(this) == 13) && m_hasThrownAll) {
        m_throwPeriod.Advance(time);
        if (m_throwPeriod.IsOver() && ModeId() == 23) {
            m_throwPeriod.Restart();
            m_fireballsLeft = 1;
            SetMode(28);
        }
    }
}

// 0x801B7FC0
void CNormalYabu1::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    static const char* SKIP_CUTSCENE = "skipcut2";
    static const char* BOSS_FIGHT_TRIGGERED = "BossFightTriggered";
    static const char* MAKE_PLAYER_RUN = "MakePlayerRunAI";
    if (message) {
        if (x_strcmp__FPCcT0(message, SKIP_CUTSCENE) == 0) {
            for (CWraithList::Position it = m_wraiths.Begin(), end = m_wraiths.End(); it != end; ++it) CWraithList::Ref(it)->End();
            CBaseVexxAI* ai = static_cast<CPlayerFields*>(static_cast<CActor*>(Player(this)))->m_ai;
            if (ai) {
                ai->unknown672 = lbl_8027D4E0;
                ai->MoveTo(m_points[3]);
                ai->unknown748 = 0.1f;
            }
            TransformIntoMonsterYabu();
        } else if (x_strcmp__FPCcT0(message, BOSS_FIGHT_TRIGGERED) == 0) {
            if (!m_fightIsInHistory) {
                SetHistory(kYabuFight, 1);
                m_fightIsInHistory = 1;
            }
        } else if (x_strcmp__FPCcT0(message, MAKE_PLAYER_RUN) == 0) {
            fn_8019BE10(Player(this), m_yourMom.Get());
            caller.End();
        }
    }
    CBaseNormalYabu::HandleHey(caller, other, message, range);
}

// 0x801B81B0: the monster comes in his place, and he dies
void CNormalYabu1::TransformIntoMonsterYabu() {
    const float height = 2.75f;
    m_monster->SetActive(1);
    vector3 position = Point(m_point);
    position.y += height;
    m_monster->SetPosition(position);
    vector3 direction = position;
    direction -= PositionOf(m_pCitadelRegion());
    direction.y = 0.0f;
    ChangeAngles(m_monster.operator->()).y = Heading(direction);
    m_isDying = 1;
    SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    m_yourMom->End();
}

// 0x801B8354
void CNormalYabu1::AdvanceReappearMode(float) {
    if (!m_animationHasEnded) return;
    if (m_isDefeated) {
        SetMode(1);
    } else if (!AllYabuSpawnDead()) {
        SetMode(23);
    } else if (!m_willDisappear) {
        SetMode(22);
    } else if (m_fireballsLeft > 0) {
        SetMode(28);
    } else {
        m_willDisappear = 0;
        SetMode(20);
    }
}

// The cause that ends the first form. In a structure, because the compiler would make a second copy of a plain string.
struct CCauseName {
    char m_text[12];
};
extern "C" const CCauseName lbl_802825AC = {"transform1"};

extern "C" const CProperty MemberProperties__Q26Bosses12CMonsterYabu[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses12CMonsterYabu = {m_ModeTable__Q26Bosses12CMonsterYabu,
                                                                               &m_ModeHierarchy__Q26Bosses9CBaseYabu};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses12CMonsterYabu[] = {
    {19, "Arise", CMonsterYabu::EnterArise, CMonsterYabu::AdvanceArise, CMonsterYabu::ExitArise, 0, 0, 0},
    {20, "AttackStab", CMonsterYabu::EnterAttackStab, CMonsterYabu::AdvanceAttackStab, CMonsterYabu::ExitAttackStab, 0, 0, 0},
    {21, "AttackSlap", CMonsterYabu::EnterAttackSlap, CMonsterYabu::AdvanceAttackSlap, CMonsterYabu::ExitAttackSlap, 0, 0, 0},
    {22, "AttackSwatLeft", CMonsterYabu::EnterAttackSwatLeft, CMonsterYabu::AdvanceAttackSwatLeft, CMonsterYabu::ExitAttackSwatLeft, 0, 0, 0},
    {23, "AttackSwatRight", CMonsterYabu::EnterAttackSwatRight, CMonsterYabu::AdvanceAttackSwatRight, CMonsterYabu::ExitAttackSwatRight, 0, 0, 0},
    {24, "AttackJump", CMonsterYabu::EnterAttackJump, CMonsterYabu::AdvanceAttackJump, CMonsterYabu::ExitAttackJump, 0, 0, 0},
    {25, "AttackLand", CMonsterYabu::EnterAttackLand, CMonsterYabu::AdvanceAttackLand, CMonsterYabu::ExitAttackLand, 0, 0, 0},
    {26, "AttackInhale", CMonsterYabu::EnterAttackInhale, CMonsterYabu::AdvanceAttackInhale, CMonsterYabu::ExitAttackInhale, 0, 0, 0},
    {27, "AttackFireBreathe", CMonsterYabu::EnterAttackFireBreathe, CMonsterYabu::AdvanceAttackFireBreathe, CMonsterYabu::ExitAttackFireBreathe, 0, 0, 0},
    {28, "SlapHit", CMonsterYabu::EnterSlapHit, CMonsterYabu::AdvanceSlapHit, CMonsterYabu::ExitSlapHit, 0, 0, 0},
    {29, "SlapMiss", CMonsterYabu::EnterSlapMiss, CMonsterYabu::AdvanceSlapMiss, CMonsterYabu::ExitSlapMiss, 0, 0, 0},
    {30, "HitInFace", CMonsterYabu::EnterHitInFace, CMonsterYabu::AdvanceHitInFace, CMonsterYabu::ExitHitInFace, 0, 0, 0},
    {31, "HitInAss", CMonsterYabu::EnterHitInAss, CMonsterYabu::AdvanceHitInAss, CMonsterYabu::ExitHitInAss, 0, 0, 0},
    {32, "OnBack", CMonsterYabu::EnterOnBack, CMonsterYabu::AdvanceOnBack, CMonsterYabu::ExitOnBack, 0, 0, 0},
    {33, "HitReaction", CMonsterYabu::EnterHitReaction, CMonsterYabu::AdvanceHitReaction, CMonsterYabu::ExitHitReaction, 0, 0, 0},
    {34, "JumpTurn", CMonsterYabu::EnterJumpTurn, CMonsterYabu::AdvanceJumpTurn, CMonsterYabu::ExitJumpTurn, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// 0x801B8430
CMonsterYabu::CMonsterYabu(const char* name, const char* className, const char* geometryFileName)
    : CBaseYabu(name, className, geometryFileName),
      m_headTurn(
        vector3(-20.0f * 0.0174532924f, -60.0f * 0.0174532924f, 0.0f),
        vector3(20.0f * 0.0174532924f, 60.0f * 0.0174532924f, 0.0f)),
      m_approachPeriod(7.0f, 2.0f),
      m_slapPeriod(10.0f, 5.0f),
      m_jumpTime(0.0f),
      unknown1684(-1),
      m_flankTimer(-1.0f),
      m_mouth(-1),
      m_hitCount(0),
      m_repeats(-1),
      m_quickTurns(0),
      m_jump(0.0f, 0.0f, 0.0f),
      m_attacksNext(0),
      m_wasInterrupted(0),
      m_isAlmostDead(0),
      m_isCharging(0) {
    unknown1192 = -1.0f;
    unknown944 = 1;
    m_animationSpeeds[0] = 2.25f;
    m_animationSpeeds[1] = 2.0f;
    m_animationSpeeds[2] = 1.5f;
    m_animationSpeeds[3] = 1.25f;
    m_animationSpeeds[4] = 1.0f;
    m_turningSpeeds[0] = 220.0f * 0.0174532924f;
    m_turningSpeeds[1] = 200.0f * 0.0174532924f;
    m_turningSpeeds[2] = 180.0f * 0.0174532924f;
    m_turningSpeeds[3] = 160.0f * 0.0174532924f;
    m_turningSpeeds[4] = 140.0f * 0.0174532924f;
    m_stunnedTimes[0] = 1.5f;
    m_stunnedTimes[1] = 1.75f;
    m_stunnedTimes[2] = 2.25f;
    m_stunnedTimes[3] = 2.5f;
    m_stunnedTimes[4] = 4.0f;
    m_waitTimes[0] = 0.75f;
    m_waitTimes[1] = 1.0f;
    m_waitTimes[2] = 1.5f;
    m_waitTimes[3] = 1.75f;
    m_waitTimes[4] = 6.0f;
    m_stabPeriods[0] = MakeRange(3.0f, 1.0f);
    m_stabPeriods[1] = MakeRange(4.0f, 1.0f);
    m_stabPeriods[2] = MakeRange(6.0f, 2.0f);
    m_stabPeriods[3] = MakeRange(7.0f, 2.0f);
    m_stabPeriods[4] = MakeRange(10.0f, 2.0f);
    m_firePeriods[0] = MakeRange(7.0f, 3.0f);
    m_firePeriods[1] = MakeRange(10.0f, 3.0f);
    m_firePeriods[2] = MakeRange(12.0f, 3.0f);
    m_firePeriods[3] = MakeRange(16.0f, 3.0f);
    m_firePeriods[4] = MakeRange(18.0f, 5.0f);
}

static const char* INHALE = "inhale";

// Takes the periods of the attacks for the health that is left.
inline int CMonsterYabu::HealthIndex() const { return (int)HealthOf(this) - 1; }
inline float CMonsterYabu::ValueNow(const CHealthTable<5>& table) const { return table.At(HealthIndex()); }
inline const CMonsterYabu::Range& CMonsterYabu::RangeNow(const Range* ranges) const { return ranges[HealthIndex()]; }
inline void CMonsterYabu::PickPeriods() {
    const Range& stab = RangeNow(m_stabPeriods);
    m_stabPeriod.Set(stab.first, stab.second);
    m_stabPeriod.Restart();
    const Range& fire = RangeNow(m_firePeriods);
    m_firePeriod.Set(fire.first, fire.second);
    m_firePeriod.Restart();
}

// 0x801B8A18
void CMonsterYabu::Setup() {
    CCreature::Setup();
    m_playerAngle.m_actor.Link(this);
    PickPeriods();
    m_privateSettings |= 0x100000;
    if (m_typeInfo) const_cast<CActorTypeInfo*>(m_typeInfo)->m_bounds.m_size *= 1.2f;
    RefreshCollisionGeometry();
}

// 0x801B8BB4
void CMonsterYabu::Update(float time) {
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        ActivateOverrideBone__6CActorCFi(this, 6);
        if (Mode(this) != 1) SetMode(1);
        CActor::Update(time);
        return;
    }
    if (ModeDetails(this) && KeepsHeadStill(ModeDetails(this)))
        ActivateOverrideBone__6CActorCFi(this, 6);
    else
        DeactivateOverrideBone__6CActorCFi(this, 6);
    if (IsDead(Player(this))) {
        if (Mode(this) != 32 && Mode(this) != 8 && Mode(this) != 13) {
            if (Mode(this) == 4 || Mode(this) == 7 || m_animationHasEnded) SetMode(13);
        }
    } else {
        m_playerAngle.Forget();
        if (Mode(this) != 1 && Mode(this) != 19 && Mode(this) != 24 && Mode(this) != 25) {
            if (Mode(this) == 4 || Mode(this) == 7) {
                if (FlatDistanceSquaredToPlayer() <= MAX_SLAP_ATTACK_DISTANCE_SQUARED && m_playerAngle.Angle() > 1.5707964f) {
                    if (m_quickTurns <= 0) {
                        if (PreviousMode(this) != 29 && x_rand2__Fii(0, 99) <= 59) {
                            m_isCharging = 1;
                            ++m_quickTurns;
                        }
                    }
                    SetMode(34);
                }
            }
            m_approachPeriod.Advance(time);
            m_stabPeriod.Advance(time);
            m_slapPeriod.Advance(time);
            m_firePeriod.Advance(time);
        }
        TurnTowardsTarget(time);
        if (Mode(this) == 4 || Mode(this) == 7) MoveTowardsTarget(time);
        DetectPlayerAttack();
    }
    CCreature::Update(time);
}

// 0x801B8FD4: the function of the head bone turns it to the player
const matrix4* CMonsterYabu::HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor) {
    CMonsterYabu* self = static_cast<CMonsterYabu*>(static_cast<CActor*>(actor));
    if (IsDead(Player(self)))
        return m2;

    matrix4 world = self->m_objectToWorld;
    world = world * *m1;
    world.AddTranslate(self->m_objectToWorld.TransformNoTranslate(vector3(0.0f, self->m_height, 0.0f)));
    self->m_headTurn.m_position = world.GetTranslation();
    CHeadTurn& look = self->m_headTurn;

    matrix4 parent;
    self->m_geometry->GetBindMatrix(bone - 1, parent);
    parent.ClearTranslation();
    parent.InvertSRT();
    world.ClearTranslation();
    world = world * parent;

    vector3 target = Player(self)->Position();
    target -= self->m_headTurn.m_position;

    vector3 forward(0.0f, 0.0f, -1.0f);
    forward = world * forward;

    float pitch = -Pitch(forward);
    float yaw = Heading(forward) + 3.1415927f;
    float targetPitch = -Pitch(target);
    float targetYaw = Heading(target) + 3.1415927f;

    yaw = Clamp(x_ModAngle2__Ff(targetYaw - yaw), look.m_low.y, look.m_high.y);
    pitch = Clamp(x_ModAngle2__Ff(targetPitch - pitch), look.m_low.x, look.m_high.x);

    const float turnRate = 0.1f;
    look.m_current.x += turnRate * x_MinAngleDiff__Fff(pitch, look.m_current.x);
    look.m_current.y += turnRate * x_MinAngleDiff__Fff(yaw, look.m_current.y);

    matrix4 local;
    self->m_geometry->GetBindMatrix(bone, local);
    local.ClearTranslation();
    self->m_headMatrix = parent;
    self->m_headMatrix = self->m_headMatrix * local;
    RotateY(self->m_headMatrix, -look.m_current.x);
    PreRotateZ(self->m_headMatrix, -look.m_current.y);
    return &self->m_headMatrix;
}

// 0x801B99A4
void CMonsterYabu::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    static const char* VEXX_HIT_MEDALLION = "VexxHitMedallion";
    static const char* LAUNCH_FIREBALL = "LaunchFireball";
    if (message) {
        if (x_strcmp__FPCcT0(message, VEXX_HIT_MEDALLION) == 0) {
            const float recent = 2.3f;
            if (Mode(this) == 32 || (Mode(this) == 12 && (float)m_hitCount < 1.0f && ModeAge(this) < recent)) {
                float health = HealthOf(this) - 1.0f;
                if (health < 1.0f) m_isDying = 1;
                SetMode(33);
                SetHealth__6CActorFfii(this, 1, 1, health);
                m_showsSkinFrames = 1;
                m_skinTime = 0.0f;
            }
        } else if (x_strcmp__FPCcT0(message, LAUNCH_FIREBALL) == 0) {
            const float time = 0.22f;
            matrix4 mouth;
            GetHotPoint__6CActorCFiR7matrix4(this, m_mouth, mouth);
            vector3 position = mouth.GetTranslation();
            CActor* fireball = SpawnActor("Fireball", MonsterYabuFireballAtr__13ResourceNames, 0, 0);
            fireball->SetPosition(position);
            static const char* THROW = "throw";
            fireball->HandleCause(6, fireball, THROW);
            // It reaches the player in 0.22 seconds, also when the player runs on.
            vector3 velocity = Velocity(Player(this));
            velocity *= x_frand__Fff(0.025f, 0.075f);
            velocity += Player(this)->Position();
            velocity -= PositionOf(fireball);
            velocity.y = m_pCitadelRegion()->m_position.y + 1.0f - PositionOf(fireball).y;
            Divide(velocity, time);
            EditVelocity(fireball) = velocity;
            m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
        }
    }
    CActor::HandleHey(caller, other, message, range);
}

// 0x801B9D48: only a hit of the head while he breathes in does something
void CMonsterYabu::HandleDamage(CDamageInfo& damage, int option) {
    static const char* HEAD = "Head";
    if (damage.m_collision && damage.m_collision->m_targetPart >= 0 && ModeId() == 29) {
        CCollisionPart* part = m_collision->m_parts[damage.m_collision->m_targetPart];
        if (x_strcmp__FPCcT0(HEAD, part->m_info.m_name.c_str()) == 0) SetMode(30);
    }
    damage.m_amount = 0.0f;
    CCreature::HandleDamage(damage, option);
}

// 0x801B9E0C: picks an attack by distance, periods and health
int CMonsterYabu::AttemptAttack() {
    const float weak = 3.0f;
    CCreature* player = Player(this);
    if (HitStunLeft(player) < 0.0001f) {
        float distance = FlatDistanceSquared(this, player);
        if (m_firePeriod.IsOver() || IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(player)) {
            if (HealthOf(this) < weak && (HealthOf(this) < 2.0f || x_rand2__Fii(0, 1) == 0)) m_repeats = 4;
            return DoFireballAttack();
        }
        if (!m_isAlmostDead) {
            if (m_slapPeriod.IsOver() && AttemptSlapAttack(0.3926991f)) return 1;
            if (m_stabPeriod.IsOver() && AttemptStabAttack()) return 1;
        }
        if (distance < MIN_SLAP_ATTACK_DISTANCE_SQUARED + 1.0f) return SetMode(7);
        if (ModeId() != 7) {
            static float jumpDistance = Square(7.0f);
            if (distance < jumpDistance && x_rand2__Fii(0, 99) <= 19 && m_playerAngle.Angle() < 0.7853982f
                && Velocity(player).LengthSquared() > Square(2.0f)) {
                // Jumps over the player, when it lands inside the citadel.
                vector3 jump = player->Position();
                jump -= Position();
                NormalizeFlat(jump);
                jump *= 11.0f;
                vector3 landing = jump;
                landing += player->Position();
                if (ContainsPoint__7CRegionCFRC7vector3(m_pCitadelRegion(), landing)) {
                    m_jump = jump;
                    m_attacksNext = 1;
                    return SetMode(34);
                }
            }
        }
    }
    return 0;
}

// 0x801BA230: jumps away first when the player is too near
int CMonsterYabu::DoFireballAttack() {
    int mode;
    if (FlatDistanceSquared(this, Player(this)) < MIN_FIREBALL_ATTACK_DISTANCE_SQUARED) {
        m_wasInterrupted = 1;
        m_isAlmostDead = 0;
        mode = 34;
        if (ModeId() == 34) SetMode(0);
    } else {
        mode = 26;
    }
    return SetMode(mode);
}

// 0x801BA304: goes around the player when the player attacks near it
void CMonsterYabu::DetectPlayerAttack() {
    static float distance = Square(7.0f);
    CCreature* player = Player(this);
    int attack = Attacker(*player).m_attackKind;
    if (attack != 0 && ModeId() == 4 && (attack == 4 || attack == 7)) {
        if (FlatDistanceSquared(this, player) <= distance && m_playerAngle.Angle() < 1.3962634f) SetMode(7);
    }
}

// 0x801BA418
void CMonsterYabu::AdvanceApproachMode(float) {
    static float nearDistance = Square(5.0f);
    float distance = FlatDistanceSquaredToPlayer();
    m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
    if (m_approachPeriod.IsOver() || distance < nearDistance) {
        if (distance < NEAR_DISTANCE_SQUARED && m_playerAngle.Angle() < 1.3962634f) SetMode(7);
    } else {
        AttemptAttack();
    }
}

// 0x801BA544
void CMonsterYabu::AdvanceFlankMode(float time) {
    m_flankTimer += time;
    if (m_flankTimer > 2.5f) {
        m_approachPeriod.Restart();
        unknown1684 = -1;
        m_flankTimer = -1.0f;
        m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
        SetMode(4);
    } else {
        const float distance = 3.5f, depth = 10.0f, level = 0.0f;
        vector3 direction = Position();
        const vector3& last = m_lastPosition;
        direction.x -= last.x;
        vector3& d = direction;
        float y = d.y - last.y, z = d.z - last.z;
        d.y = y;
        d.z = z;
        NormalizeAll(direction);
        if (!CliffCheckSphereCast(direction, distance, level, depth, level)) {
            if (!AttemptAttack()) FlankTarget();
        } else {
            m_flankTimer = -1.0f;
            SetMode(34);
        }
    }
}

// 0x801BA744
void CMonsterYabu::ExitAriseMode() {
    m_approachPeriod.Restart();
    m_stabPeriod.Restart();
    m_slapPeriod.Restart();
    m_firePeriod.Restart();
}

// 0x801BA86C
void CMonsterYabu::EnterAttackJumpMode() {
    ResetTargets();
    m_jumpTime = -1.0f;
    PickPeriods();
    m_slapPeriod.Restart();
}

// 0x801BA9F4: above the screen, it goes to the player, or to the nearest point when the player is outside the citadel.
void CMonsterYabu::AdvanceAttackJumpMode(float time) {
    const float delay = 0.4f;
    if (ModeTime() > delay) {
        TurnOffCollisionWithPlayer(0.0f);
        if (ModeTime() > 0.9f) RemovePublicSetting((PublicSettingType)0x10000);
    }
    if (!m_animationHasEnded) return;
    if (m_jumpTime < 0.0f) {
        m_jumpTime = 0.0f;
        const vector3& target = Player(this)->Position();
        if (ContainsPoint__7CRegionCFRC7vector3(m_pCitadelRegion(), target)) {
            vector3 position = target;
            position.y = Position().y;
            SetPosition(position);
        } else {
            float nearest = Distance(m_points[0], target);
            int found = 0;
            for (int i = 1; i <= 5; i++) {
                float distance = Distance(m_points[i], target);
                if (distance < nearest) {
                    nearest = distance;
                    found = i;
                }
            }
            vector3 position = Point(found);
            position.y = Position().y;
            SetPosition(position);
        }
    } else {
        m_jumpTime += time;
        if (m_jumpTime > 0.55f) SetMode(25);
    }
}

// 0x801BAC3C: turns around when the player is behind it
void CMonsterYabu::AdvanceSlapMissMode(float) {
    if (DistanceSquared(this, Player(this)) < Square(5.0f)) {
        vector3 forward = ForwardInWorld();
        vector3 toPlayer = Player(this)->Position();
        toPlayer -= m_headTurn.m_position;
        NormalizeFlat(forward);
        NormalizeFlat(toPlayer);
        if (x_acos__Ff(Dot(forward, toPlayer)) > 1.0471976f) {
            SetMode(34);
            return;
        }
    }
    if (m_animationHasEnded) SetMode(4);
}

// 0x801BAE68: jumps over the player, or back to the middle of the citadel, or just turns
void CMonsterYabu::EnterJumpTurnMode() {
    if (!m_isCharging) {
        const float flightTime = 0.75f, distance = 17.5f, slow = 2.0f;
        m_quickTurns = 0;
        vector3 way;
        if (m_attacksNext) {
            way = m_jump;
            m_speedMultiplier = 4.0f;
        } else {
            way = PositionOf(m_pCitadelRegion());
            way -= Position();
            NormalizeFlat(way);
            way *= distance;
            TurnFlat(way, x_frand__Fff(-0.3926991f, 0.3926991f));
            m_speedMultiplier = slow;
        }
        vector3 velocity;
        float gravity = -Gravity(this) * GravityOf(m_level);
        FindLaunchForTime__10TrajectoryFR7vector3RC7vector3ff(velocity, way, flightTime, gravity);
        SetVelocity(this, velocity);
    } else {
        SetAnimationMultiplier(1.25f, 1);
        m_speedMultiplier = 6.0f;
    }
    ResetTargets();
    m_turnTarget.Set(Player(this)->Position());
    UseGroundInfo__6CActorFi(this, 1);
    TurnOffCollisionWithPlayer(0.0f);
}

inline void Stop(CActor* actor) {
    if (actor->m_physics == 0) actor->AddPhysics();
    vector3& velocity = actor->m_physics->m_velocity;
    velocity.z = 0.0f;
    velocity.y = 0.0f;
    velocity.x = 0.0f;
}

inline int CMonsterYabu::TryRangedAttack(float maximumAngle) {
    if (m_playerAngle.Angle() < maximumAngle) {
        float distance = FlatDistanceSquaredToPlayer();
        if (MIN_SLAP_ATTACK_DISTANCE_SQUARED <= distance && distance <= MAX_SLAP_ATTACK_DISTANCE_SQUARED) return SetMode(21);
    }
    return 0;
}

inline int CMonsterYabu::TryCloseAttack() {
    if (m_playerAngle.Angle() < 1.0471976f && FlatDistanceSquaredToPlayer() < MAX_STAB_ATTACK_DISTANCE_SQUARED) return SetMode(20);
    return 0;
}

// 0x801BB0E4
void CMonsterYabu::AdvanceJumpTurnMode(float) {
    if (ModeTime() > 0.5f && Touched(this) != 0 && Touched(this)->m_isValid != 0) {
        Stop(this);
        TurnOnCollisionWithPlayer();
    }
    if (m_animationHasEnded == 0) {
        return;
    }
    if (m_wasInterrupted != 0) {
        m_wasInterrupted = 0;
        SetMode(26);
    } else if (m_attacksNext != 0) {
        m_attacksNext = 0;
        switch (x_rand2__Fii(0, 1)) {
        case 0:
            if (TryRangedAttack(0.3926991f)) return;
            break;
        case 1:
            if (TryCloseAttack()) return;
            break;
        default:
            return;
        }
        SetMode(4);
    } else if (m_isCharging != 0) {
        if (x_rand2__Fii(0, 1) == 0) {
            if (TryRangedAttack(0.7853982f)) return;
        } else {
            if (TryCloseAttack()) return;
        }
        SetMode(4);
    } else {
        SetMode(4);
    }
}

namespace {
const char* EXPLODE_CAUSE_NAME = "Explode";
}

// 0x801BB498: explodes when it is too far away. Otherwise it follows the player, or flies on once it was near the player.
void CNormalYabu2::CYabuBigFireball::Update(float time) {
    if (Spawned(this) && !TargetOf(m_yabu)) m_yabu.Link(Spawned(this));
    static float farDistance = Square(30.0f);
    if ((m_isHitAway || m_isPastPlayer) && DistanceBetween(this, m_pCitadelRegion()) > farDistance) {
        HandleCause(6, this, EXPLODE_CAUSE_NAME);
    } else {
        if (m_player) {
            if (m_isPastPlayer || DistanceBetween(this, m_player) < Square(5.0f)) {
                if (!m_isPastPlayer) {
                    m_isPastPlayer = 1;
                    m_goal = Position();
                    m_goal -= m_lastPosition;
                    NormalizeAll(m_goal);
                    m_goal *= 1000.0f;
                    m_goal += PositionOf(m_player);
                }
                m_moveTarget.Set(m_goal);
            } else {
                vector3 goal = PositionOf(m_player);
                if (!static_cast<CNormalYabu2*>(m_yabu())->m_pillars.IsEmpty()) {
                    float height = Position().y - PositionOf(m_player).y;
                    goal.y = Position().y - height * height * height * 0.2f;
                }
                m_moveTarget.Set(goal);
            }
        } else {
            m_moveTarget.Set(m_goal);
        }
        MoveTowardsTarget(time);
    }
    CCreature::Update(time);
}

inline int IsPlayer(const CActor& actor) {
    int isPlayer = 1;
    if (!(actor.m_kinds & 8)) isPlayer = 0;
    return isPlayer;
}

// 0x801BB820: hurts Yabu when it was hit back at him, and otherwise the player
void CNormalYabu2::CYabuBigFireball::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    CNormalYabu2* yabu = static_cast<CNormalYabu2*>(m_yabu());
    if (m_isHitBack) {
        if (TargetOf(m_yabu) == &other && yabu->m_pillars.IsEmpty()) {
            float health = HealthOf(m_yabu.operator->()) - 1.0f;
            CCreature* hit = static_cast<CCreature*>(m_yabu());
            if (health == 0.0f)
                hit->m_isDying = 1;
            else
                hit->SetMode(24);
            SetHealth__6CActorFfii(hit, 1, 1, health);
        }
    } else if (IsPlayer(other)) {
        HandleCause(6, this, EXPLODE_CAUSE_NAME);
        BounceAndDamage(*Player(this));
    }
    CCreature::HandleCollisionToActor(other, collision, response);
}

inline bool IsLinked(const ActorRef& actor) {
    bool isLinked = true;
    if (!actor.m_target) isLinked = false;
    return isLinked;
}

// 0x801BB990: explodes for the attacks 7 and 8, and when its goal is within 3 units. When it is between the player and the goal (120 degrees
// or more) and the player faces the goal (within 45 degrees), it flies to the goal: the pillar under Yabu, or Yabu himself. Otherwise it flies
// away from the player, 30 degrees to the side.
void CNormalYabu2::CYabuBigFireball::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    static const char* YABU_KILLED = "YabuKilled";
    CCreature::HandleAttackFromPlayer(player, attack, damage);
    CActor* actor = &reinterpret_cast<CActor&>(player);
    if (attack == 8) {
        HandleCause(6, this, EXPLODE_CAUSE_NAME);
        return;
    }
    if (attack == 7) {
        HandleCause(6, this, EXPLODE_CAUSE_NAME);
        return;
    }
    bool isHitBack = false;
    CNormalYabu2* yabu = static_cast<CNormalYabu2*>(m_yabu());
    CActor* goal = 0;
    if (IsLinked(m_yabu)) {
        if (!yabu->m_pillars.IsEmpty())
            goal = yabu->m_pillar->second;
        else
            goal = yabu;
        m_player = 0;
        if (FlatDistanceSquared(this, goal) > Square(3.0f)) {
            static float betweenCosine = x_cos__Ff(2.0943952f);
            vector3 toGoal = PositionOf(goal);
            toGoal -= Position();
            vector3 toPlayer = PositionOf(actor);
            toPlayer -= Position();
            NormalizeFlat(toGoal);
            NormalizeFlat(toPlayer);
            if (Dot(toPlayer, toGoal) < betweenCosine) {
                static float facingCosine = x_cos__Ff(0.7853982f);
                vector3 playerToGoal = PositionOf(goal);
                playerToGoal -= PositionOf(actor);
                vector3 forward = actor->ForwardInWorld();
                NormalizeFlat(playerToGoal);
                NormalizeFlat(forward);
                isHitBack = Dot(forward, playerToGoal) > facingCosine;
            }
        } else {
            HandleCause(6, this, EXPLODE_CAUSE_NAME);
        }
    }
    if (!isHitBack) {
        if (attack != 7) {
            const float turn = 0.5235988f;
            vector3 away = PositionOf(actor);
            away -= Position();
            away *= 100.0f;
            TurnFlat(away, turn);
            m_goal = Position();
            m_goal += away;
            m_isHitAway = 1;
            m_alsoIgnores |= 8;
        }
    } else {
        m_alsoIgnores &= ~256;
        m_goal = PositionOf(goal);
        m_isHitBack = 1;
        m_goal.y += 0.5f;
        m_alsoIgnores |= 8;
        if (yabu->m_pillars.IsEmpty() && HealthOf(yabu) == 1.0f) {
            m_goal.y += 2.0f;
            m_yabu->HandleCause(6, m_yabu.Get(), YABU_KILLED);
            static_cast<CCreature*>(m_yabu.operator->())->SetMode(30);
            m_alsoIgnores &= ~64;
            m_collidesWith |= 64;
        }
    }
}

static const char* PILLAR1 = "pillar1";
static const char* PILLAR2 = "pillar2";
static const char* PILLAR3 = "pillar3";
static const char* PILLAR4 = "pillar4";
static const char* PILLAR5 = "pillar5";
static const char* PILLAR6 = "pillar6";
static const char* PILLAR_POINT1 = "PillarPoint1";
static const char* PILLAR_POINT2 = "PillarPoint2";
static const char* PILLAR_POINT3 = "PillarPoint3";
static const char* PILLAR_POINT4 = "PillarPoint4";
static const char* PILLAR_POINT5 = "PillarPoint5";
static const char* PILLAR_POINT6 = "PillarPoint6";
static const char* PILLAR_POINT = "pillarpoint";

extern "C" const CProperty MemberProperties__Q26Bosses12CNormalYabu2[] = {
    {0, 0, 0, 0},
};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses12CNormalYabu2 = {m_ModeTable__Q26Bosses12CNormalYabu2,
                                                                               &m_ModeHierarchy__Q26Bosses15CBaseNormalYabu};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses12CNormalYabu2[] = {
    {27, "MissingAmulet", CNormalYabu2::EnterMissingAmulet, CNormalYabu2::AdvanceMissingAmulet, CNormalYabu2::ExitMissingAmulet, 0, 0, 0},
    {28, "ThrowBig", CNormalYabu2::EnterThrowBigFireball, CNormalYabu2::AdvanceThrowBigFireball, CNormalYabu2::ExitThrowBigFireball, 0, 0, 0},
    {29, "SummonColumn", CNormalYabu2::EnterSummonColumn, CNormalYabu2::AdvanceSummonColumn, CNormalYabu2::ExitSummonColumn, 0, 0, 0},
    {30, "DeathReaction", CNormalYabu2::EnterDeathReaction, CNormalYabu2::AdvanceDeathReaction, CNormalYabu2::ExitDeathReaction, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

// 0x801BC018
CNormalYabu2::CNormalYabu2(const char* name, const char* className, const char* geometryFileName)
    : CBaseNormalYabu(name, className, geometryFileName), m_pillars(6), m_pillar(0), m_pillarPoint(0), m_fireball(0), m_missesAmulet(1),
      m_makesWraiths(1), m_usesPillars(0), m_waitsForWraiths(0), m_pillarIsRaised(0), unknown1608(1) {
    m_rounds = 1;
    m_wraithsCanBeHurt = 1;
}

// 0x801BC134: finds the pillars and the points on top of them
void CNormalYabu2::Begin() {
    CBaseYabu::Begin();
    for (LevelActors actor(FirstActor(m_level)); actor.HasMore(); ++actor) {
        if (IsNamed(*actor, PILLAR_POINT)) {
            m_pillarPoint = *actor;
        } else if (IsNamed(*actor, PILLAR1)) {
            m_pillars[0].first = *actor;
        } else if (IsNamed(*actor, PILLAR2)) {
            m_pillars[1].first = *actor;
        } else if (IsNamed(*actor, PILLAR3)) {
            m_pillars[2].first = *actor;
        } else if (IsNamed(*actor, PILLAR4)) {
            m_pillars[3].first = *actor;
        } else if (IsNamed(*actor, PILLAR5)) {
            m_pillars[4].first = *actor;
        } else if (IsNamed(*actor, PILLAR6)) {
            m_pillars[5].first = *actor;
        } else if (IsNamed(*actor, PILLAR_POINT1)) {
            m_pillars[0].second = *actor;
        } else if (IsNamed(*actor, PILLAR_POINT2)) {
            m_pillars[1].second = *actor;
        } else if (IsNamed(*actor, PILLAR_POINT3)) {
            m_pillars[2].second = *actor;
        } else if (IsNamed(*actor, PILLAR_POINT4)) {
            m_pillars[3].second = *actor;
        } else if (IsNamed(*actor, PILLAR_POINT5)) {
            m_pillars[4].second = *actor;
        } else if (IsNamed(*actor, PILLAR_POINT6)) {
            m_pillars[5].second = *actor;
        }
    }
}

// 0x801BC3DC
void CNormalYabu2::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    static const char* RAISE_PILLAR = "RaisePillar";
    static const char* PUT_YABU2_INTO_IDLE = "Whatever";
    static const char* START_ENCOUNTER = "Whatever2";
    static const char* CUTSCENE_SKIPPED = "cutscene3skipped";
    if (message) {
        if (x_strcmp__FPCcT0(message, PUT_YABU2_INTO_IDLE) == 0) {
            SetActive(1);
            SetRendered(0);
            SetMode(25);
        } else if (x_strcmp__FPCcT0(message, START_ENCOUNTER) == 0) {
            m_missesAmulet = 0;
            m_waitsForWraiths = 1;
            SetMode(20);
        } else if (x_strcmp__FPCcT0(message, RAISE_PILLAR) == 0) {
            CActor* pillar = m_pillar->first;
            pillar->HandleCause(6, pillar, pillar->m_name);
        } else if (x_strcmp__FPCcT0(message, CUTSCENE_SKIPPED) == 0) {
            m_missesAmulet = 0;
            m_waitsForWraiths = 1;
            if (!m_isActive) {
                SetActive(1);
                SetRendered(0);
                SetMode(25);
            } else {
                SetMode(20);
            }
        }
    }
    CBaseNormalYabu::HandleHey(caller, other, message, range);
}

static const char* BIG_FIREBALL = "big1";

// 0x801BC54C: pushes the player away from the pillar, more when nearer
// Name INFERRED (not recovered): describes what the code does.
void CNormalYabu2::PushPlayerFromPillar() {
    static float reachNow = Square(8.0f);
    CCreature* player = Player(this);
    CActor* point = m_pillar->second;
    float distance = FlatDistanceSquared(point, player);
    float reach = reachNow;
    if (distance < reach) {
        vector3 push = player->Position();
        push -= PositionOf(point);
        push.y = 0.0f;
        NormalizeAll(push);
        push *= (reach - distance) / reach;
        player->m_movement += push;
    }
}

// Taunts once after each hit of the player.
inline void CNormalYabu2::WatchPlayer() {
    if (AllYabuSpawnDead()) {
        SetMode(22);
    } else if (HitStunLeft(Player(this)) > 0.0f) {
        if (m_canTaunt) {
            m_canTaunt = 0;
            SetMode(13);
        }
    } else {
        m_canTaunt = 1;
    }
}

// 0x801BC718
void CNormalYabu2::AdvanceIdle2Mode(float) {
    if (m_makesWraiths) {
        WatchPlayer();
    } else {
        int throws = 0;
        if (!m_waitsForWraiths) {
            CYabuBigFireball* fireball = static_cast<CYabuBigFireball*>(m_fireball());
            if (!fireball || fireball->m_isHitAway) throws = SetMode(28);
        }
        if (!throws) WatchPlayer();
    }
}

// 0x801BC8A8: comes back on a pillar, or at one of the points when there is none
void CNormalYabu2::EnterReappearMode() {
    if (m_makesWraiths) {
        m_pillar = FindPillar(m_pillars, m_pillars[1]);
        vector3 position = PositionOf(m_pillar->second);
        position.y = m_startPosition.y;
        SetPosition(position);
    } else if (!m_usesPillars || m_pillars.IsEmpty()) {
        vector3 position;
        GetReappearPoint(position);
        position.y = m_startPosition.y;
        SetPosition(position);
    } else {
        m_pillar = FindPillar(m_pillars, m_pillars[x_rand2__Fii(0, m_pillars.Size() - 1)]);
        const vector3& position = PositionOf(m_pillar->second);
        SetPosition(position);
        m_pillarPoint->SetPosition(position);
    }
    ChangeAngles(this).y += YawTo(*m_pCitadelRegion());
    m_collidesWith |= 2;
    ResetTargets();
    SetRendered(1);
}

// String of the inline functions that wait for a resource; not used in this build.
extern "C" const char lbl_80282CBC[] = "Blocking on an async load for CRC=%x.\n";
extern "C" const float lbl_80282CE4 = 0.0f;

// 0x801BCA50 (268 bytes): the compiler made it in the original, for the static members and variables of this file and one of a header
extern "C" void fn_801BCA50(int initialize, int priority) {
    if (priority != 0xFFFF) return;
    if (initialize) {
        staticObject.m_value = 0;
        CBaseYabu::m_pCitadelRegion.m_links[0] = 0;
        CBaseYabu::m_pCitadelRegion.m_links[1] = 0;
        CBaseYabu::m_pCitadelRegion.m_target = 0;
        INHIBIT_DISTANCE_SQUARED = Square(10.0f);
        CNormalYabu1::m_pYabu.m_links[0] = 0;
        CNormalYabu1::m_pYabu.m_links[1] = 0;
        CNormalYabu1::m_pYabu.m_target = 0;
        NEAR_DISTANCE_SQUARED = Square(12.0f);
        MIN_FIREBALL_ATTACK_DISTANCE_SQUARED = Square(12.0f);
        MIN_SLAP_ATTACK_DISTANCE_SQUARED = Square(2.5f);
        MAX_SLAP_ATTACK_DISTANCE_SQUARED = Square(6.0f);
        MAX_STAB_ATTACK_DISTANCE_SQUARED = Square(10.0f);
    } else {
        Unlink(CNormalYabu1::m_pYabu);
        Unlink(CBaseYabu::m_pCitadelRegion);
    }
}

inline int CBaseYabu::ParseBaseYabuProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, lbl_80281FC4) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

inline int CBaseNormalYabu::ParseNormalYabuProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, lbl_8028213C) != 0)
        parsed = 1;
    else if (ParseBaseYabuProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

inline int CBaseNormalYabu::CBaseYabuShadowWraith::ParseBaseShadowProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, lbl_8028206C) != 0)
        parsed = 1;
    else if (CBaseShadowWraith::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// Waits out of sight, 3 units lower, until it is time to come back at another point.
inline void CBaseNormalYabu::HideInGround(float time) {
    if (m_animationHasEnded) {
        SetRendered(0);
        m_alsoIgnores |= 0x28;
        if (!m_isLowered) {
            m_isLowered = 1;
            vector3 position = Position();
            position.y -= 3.0f;
            SetPosition(position);
        }
        m_hiddenTime -= time;
        if (m_hiddenTime < 0.0f) {
            vector3 position = Position();
            position.y += 3.0f;
            SetPosition(position);
            SetMode(25);
        }
    }
}

inline void CBaseNormalYabu::HideNow() {
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    if (m_hiddenTime < 0.0f) m_hiddenTime = 0.5f;
    m_isLowered = 0;
}

// Taunts once after each hit of the player.
inline void CBaseNormalYabu::WatchWraiths() {
    if (AllYabuSpawnDead()) {
        SetMode(22);
    } else if (HitStunLeft(Player(this)) > 0.0f) {
        if (m_canTaunt) {
            m_canTaunt = 0;
            SetMode(13);
        }
    } else {
        m_canTaunt = 1;
    }
}

// Of functions whose separate copies the original linker removed
extern "C" const float lbl_80282CF8[] = {0.0f, 0.0f, 0.0f};

// 0x801BCB5C (12 bytes)
const CActorModeInfo* CBaseYabu::ModeTable() const {
    return m_ModeTable__Q26Bosses9CBaseYabu;
}

// 0x801BCB68 (12 bytes)
const CActorModeInfoList* CBaseYabu::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses9CBaseYabu;
}

// 0x801BCB74 (104 bytes)
int CBaseYabu::ParseProperty(CTextFileParser& parser) {
    return ParseBaseYabuProperty(parser);
}

// 0x801BCBDC (4 bytes)
void CBaseYabu::EnterModeAfterCollisionWithPlayer(CActor&) {}

// 0x801BCBE0 (48 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CBaseYabu::HandleDamage(CDamageInfo& damage, int option) {
    damage.m_amount = 0.0f;
    CCreature::HandleDamage(damage, option);
}

// 0x801BCC10 (4 bytes)
void CBaseYabu::HandleBeingHurt() {}

// 0x801BCC14 (4 bytes)
void CBaseYabu::DetectAndTargetPlayer() {}

// 0x801BCC18 (8 bytes)
int CBaseYabu::ShouldIgnoreObstacleHandling() const {
    return 1;
}

// 0x801BCC20 (12 bytes)
const CActorModeInfo* CBaseNormalYabu::CBaseYabuShadowWraith::ModeTable() const {
    return m_ModeTable__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith;
}

// 0x801BCC2C (12 bytes)
const CActorModeInfoList* CBaseNormalYabu::CBaseYabuShadowWraith::ModeHierarchy() const {
    return &m_ModeHierarchy__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith;
}

// 0x801BCC38 (4 bytes)
void CBaseNormalYabu::CBaseYabuShadowWraith::HandleSuccessfulAttack() {}

// 0x801BCC3C (104 bytes)
int CBaseNormalYabu::CBaseYabuShadowWraith::ParseProperty(CTextFileParser& parser) {
    return ParseBaseShadowProperty(parser);
}

// 0x801BCCA4 (4 bytes)
void CBaseNormalYabu::CBaseYabuShadowWraith::HandleBeingHurt() {}

// 0x801BCCA8 (8 bytes)
int CBaseNormalYabu::CBaseYabuShadowWraith::ShouldIgnoreObstacleHandling() const {
    return 1;
}

// 0x801BCCB0 (56 bytes)
int CBaseNormalYabu::CBaseYabuShadowWraith::DoRecover() {
    return SetMode(2);
}

// 0x801BCCE8 (8 bytes)
int CBaseNormalYabu::CBaseYabuShadowWraith::DoStunned() {
    return 0;
}

// 0x801BCCF0 (76 bytes)
int CBaseNormalYabu::CBaseYabuShadowWraith::EnterAttackOrNextBestMode() {
    m_enemy.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
    return CBaseShadowWraith::EnterAttackOrNextBestMode();
}

// 0x801BCD3C (32 bytes)
void CBaseNormalYabu::CBaseYabuShadowWraith::EnterIdleMode() {
    ResetTargets();
}

// 0x801BCD5C (80 bytes)
void CBaseNormalYabu::CBaseYabuShadowWraith::AdvanceIdleMode(float) {
    if (!(m_ignorePlayerTimeLeft > 0.0f)) SetMode(4);
}

// 0x801BCDAC (4 bytes)
void CBaseNormalYabu::CBaseYabuShadowWraith::ExitIdleMode() {}

// 0x801BCDB0 (4 bytes)
void CBaseNormalYabu::CBaseYabuShadowWraith::ExitApproachMode() {}

// 0x801BCDB4 (12 bytes)
const CActorModeInfo* CBaseNormalYabu::CYabuShadowWraith::ModeTable() const {
    return m_ModeTable__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith;
}

// 0x801BCDC0 (12 bytes)
const CActorModeInfoList* CBaseNormalYabu::CYabuShadowWraith::ModeHierarchy() const {
    return &m_ModeHierarchy__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith;
}

// 0x801BCDCC (80 bytes)
extern "C" void __dt__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFv(CBaseNormalYabu::CYabuShadowWraith* self, int flags) {
    SetMethodTable(self, __vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith);
    destroyPointer(&self->m_yabu, 2);
    __dt__17CBaseShadowWraithFv(self, flags);
}

// Of the separate copy of the constructor of CYabuShadowWraith, which the original linker removed
extern "C" const float lbl_80282D0C = 0.0f;

// 0x801BCE1C (140 bytes)
CActor* CBaseNormalYabu::CYabuShadowWraith::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CYabuShadowWraith(name, className, geometryFileName);
}

// 0x801BCEA8 (172 bytes)
void CBaseNormalYabu::CYabuShadowWraith::HandleSuccessfulAttack() {
    m_ignorePlayerTimeLeft = m_times.m_ignorePlayer.Pick();
    SetMode(2);
}

// 0x801BCF54 (196 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CBaseNormalYabu::CYabuShadowWraith::HandleDeath() {
    if (m_isDying && !unknown942) {
        SetModeLocked(this, 0);
        DoDie();
        CActor::HandleDeath();
        unknown942 = 1;
    } else {
        CCreature* player = Player(this);
        if (player) player->HandleCause(51, 0, this);
    }
}

// 0x801BD018 (148 bytes)
int CBaseNormalYabu::CYabuShadowWraith::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith) != 0)
        parsed = 1;
    else if (ParseBaseShadowProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801BD0AC (160 bytes)
void CBaseNormalYabu::CYabuShadowWraith::Update(float time) {
    CBaseShadowWraith::Update(time);
    AddPublicSetting((PublicSettingType)0x80000);
    if (Position().y < -1.0f && !IsDead(this)) {
        m_isDying = 1;
        SetHealth__6CActorFfii(this, 1, 1, 0.0f);
    }
}

// 0x801BD14C (56 bytes)
int CBaseNormalYabu::CYabuShadowWraith::EnterPatrolOrNextBestMode() {
    return SetMode(2);
}

// 0x801BD184 (140 bytes)
void CBaseNormalYabu::CYabuShadowWraith::AdvanceIdleMode(float) {
    if (PreviousMode(this) == 5) {
        SetMode(2);
    } else if (!(m_ignorePlayerTimeLeft > 0.0f)) {
        SetMode(4);
    }
}

// 0x801BD210 (64 bytes)
void CBaseNormalYabu::CYabuShadowWraith::EnterApproachMode() {
    SetTargets(Player(this));
}

// 0x801BD250 (4 bytes)
void CBaseNormalYabu::CYabuShadowWraith::ExitFlankMode() {}

// Of the separate copy of the constructor of CBaseNormalYabu, which the original linker removed
extern "C" const float lbl_80282D28 = -1.0f;

// 0x801BD254 (12 bytes)
const CActorModeInfo* CBaseNormalYabu::ModeTable() const {
    return m_ModeTable__Q26Bosses15CBaseNormalYabu;
}

// 0x801BD260 (12 bytes)
const CActorModeInfoList* CBaseNormalYabu::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses15CBaseNormalYabu;
}

// 0x801BD26C (52 bytes)
void CBaseNormalYabu::EnterInhibitPlayer(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).EnterInhibitPlayerMode();
}

// 0x801BD2A0 (52 bytes)
void CBaseNormalYabu::AdvanceInhibitPlayer(CActor& actor, float time) {
    static_cast<CBaseNormalYabu&>(actor).AdvanceInhibitPlayerMode(time);
}

// 0x801BD2D4 (52 bytes)
void CBaseNormalYabu::ExitInhibitPlayer(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).ExitInhibitPlayerMode();
}

// 0x801BD308 (52 bytes)
void CBaseNormalYabu::EnterSummonWraiths(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).EnterSummonWraithsMode();
}

// 0x801BD33C (52 bytes)
void CBaseNormalYabu::AdvanceSummonWraiths(CActor& actor, float time) {
    static_cast<CBaseNormalYabu&>(actor).AdvanceSummonWraithsMode(time);
}

// 0x801BD370 (52 bytes)
void CBaseNormalYabu::ExitSummonWraiths(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).ExitSummonWraithsMode();
}

// 0x801BD3A4 (52 bytes)
void CBaseNormalYabu::EnterPoint(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).EnterPointMode();
}

// 0x801BD3D8 (52 bytes)
void CBaseNormalYabu::AdvancePoint(CActor& actor, float time) {
    static_cast<CBaseNormalYabu&>(actor).AdvancePointMode(time);
}

// 0x801BD40C (52 bytes)
void CBaseNormalYabu::ExitPoint(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).ExitPointMode();
}

// 0x801BD440 (52 bytes)
void CBaseNormalYabu::EnterScream(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).EnterScreamMode();
}

// 0x801BD474 (52 bytes)
void CBaseNormalYabu::AdvanceScream(CActor& actor, float time) {
    static_cast<CBaseNormalYabu&>(actor).AdvanceScreamMode(time);
}

// 0x801BD4A8 (52 bytes)
void CBaseNormalYabu::ExitScream(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).ExitScreamMode();
}

// 0x801BD4DC (52 bytes)
void CBaseNormalYabu::EnterIdle2(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).EnterIdle2Mode();
}

// 0x801BD510 (52 bytes)
void CBaseNormalYabu::AdvanceIdle2(CActor& actor, float time) {
    static_cast<CBaseNormalYabu&>(actor).AdvanceIdle2Mode(time);
}

// 0x801BD544 (52 bytes)
void CBaseNormalYabu::ExitIdle2(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).ExitIdle2Mode();
}

// 0x801BD578 (52 bytes)
void CBaseNormalYabu::EnterDisappear(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).EnterDisappearMode();
}

// 0x801BD5AC (52 bytes)
void CBaseNormalYabu::AdvanceDisappear(CActor& actor, float time) {
    static_cast<CBaseNormalYabu&>(actor).AdvanceDisappearMode(time);
}

// 0x801BD5E0 (52 bytes)
void CBaseNormalYabu::ExitDisappear(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).ExitDisappearMode();
}

// 0x801BD614 (52 bytes)
void CBaseNormalYabu::EnterReappear(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).EnterReappearMode();
}

// 0x801BD648 (52 bytes)
void CBaseNormalYabu::AdvanceReappear(CActor& actor, float time) {
    static_cast<CBaseNormalYabu&>(actor).AdvanceReappearMode(time);
}

// 0x801BD67C (52 bytes)
void CBaseNormalYabu::ExitReappear(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).ExitReappearMode();
}

// 0x801BD6B0 (52 bytes)
void CBaseNormalYabu::EnterVictory(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).EnterVictoryMode();
}

// 0x801BD6E4 (52 bytes)
void CBaseNormalYabu::AdvanceVictory(CActor& actor, float time) {
    static_cast<CBaseNormalYabu&>(actor).AdvanceVictoryMode(time);
}

// 0x801BD718 (52 bytes)
void CBaseNormalYabu::ExitVictory(CActor& actor) {
    static_cast<CBaseNormalYabu&>(actor).ExitVictoryMode();
}

// 0x801BD74C (92 bytes)
extern "C" void __dt__Q26Bosses15CBaseNormalYabuFv(CBaseNormalYabu* self, int flags) {
    SetMethodTable(self, __vt__Q26Bosses15CBaseNormalYabu);
    destroyWraiths(&self->m_wraiths, 0);
    SetMethodTable(self, __vt__Q26Bosses9CBaseYabu);
    __dt__13CBossCreatureFv(self, flags);
}

// 0x801BD7A8 (148 bytes)
int CBaseNormalYabu::ParseProperty(CTextFileParser& parser) {
    return ParseNormalYabuProperty(parser);
}

// 0x801BD83C (72 bytes)
void CBaseNormalYabu::HandleAllResourcesLoaded(CGeometry* geometry) {
    CCreature::HandleAllResourcesLoaded(geometry);
    SetMode(1);
}

// 0x801BD884 (48 bytes)
void CBaseNormalYabu::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    damage = 0.0f;
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801BD8B4 (80 bytes)
int CBaseNormalYabu::AllYabuSpawnDead() const {
    return m_wraiths.IsEmpty() && m_summonsLeft <= 0;
}

// 0x801BD904 (200 bytes)
void CBaseNormalYabu::StartSpawnApproachTimers() {
    SendWraiths();
}

// 0x801BD9CC (32 bytes)
void CBaseNormalYabu::EnterIdleMode() {
    ResetTargets();
}

// 0x801BD9EC (4 bytes)
void CBaseNormalYabu::AdvanceIdleMode(float) {}

// 0x801BD9F0 (4 bytes)
void CBaseNormalYabu::ExitIdleMode() {}

// 0x801BD9F4 (72 bytes)
void CBaseNormalYabu::AdvanceTauntMode(float) {
    if (m_animationHasEnded) SetMode(23);
}

// 0x801BDA3C (4 bytes)
void CBaseNormalYabu::ExitTauntMode() {}

// 0x801BDA40 (68 bytes)
void CBaseNormalYabu::EnterIdle2Mode() {
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801BDA84 (200 bytes)
void CBaseNormalYabu::AdvanceIdle2Mode(float) {
    WatchWraiths();
}

// 0x801BDB4C (4 bytes)
void CBaseNormalYabu::ExitIdle2Mode() {}

// 0x801BDB50 (92 bytes)
void CBaseNormalYabu::EnterDisappearMode() {
    HideNow();
}

// 0x801BDBAC (288 bytes)
void CBaseNormalYabu::AdvanceDisappearMode(float time) {
    if (m_animationHasEnded) {
        SetRendered(0);
        m_alsoIgnores |= 0x28;
        if (!m_isLowered) {
            m_isLowered = 1;
            vector3 position = Position();
            position.y -= 3.0f;
            SetPosition(position);
        }
        m_hiddenTime -= time;
        if (m_hiddenTime < 0.0f) {
            vector3 position = Position();
            position.y += 3.0f;
            SetPosition(position);
            SetMode(25);
        }
    }
}

// 0x801BDCCC (76 bytes)
void CBaseNormalYabu::ExitDisappearMode() {
    SetRendered(1);
    m_alsoIgnores &= ~0x28;
    m_hiddenTime = -1.0f;
}

// 0x801BDD18 (4 bytes)
void CBaseNormalYabu::EnterVictoryMode() {}

// 0x801BDD1C (4 bytes)
void CBaseNormalYabu::AdvanceVictoryMode(float) {}

// 0x801BDD20 (4 bytes)
void CBaseNormalYabu::ExitVictoryMode() {}

// 0x801BDD24 (88 bytes)
void CBaseNormalYabu::EnterSummonWraithsMode() {
    m_turnTarget.Set(PositionOf(m_pCitadelRegion()));
    if (m_summonsLeft < 0) m_summonsLeft = m_summonCount;
}

// 0x801BDD7C (72 bytes)
void CBaseNormalYabu::AdvanceSummonWraithsMode(float) {
    if (m_animationHasEnded) SetMode(21);
}

// 0x801BDDC4 (120 bytes)
void CBaseNormalYabu::EnterInhibitPlayerMode() {
    Player(this)->HandleMessage(this, 5, 0, 0);
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801BDE3C (104 bytes)
void CBaseNormalYabu::AdvanceInhibitPlayerMode(float) {
    const float longest = 1.25f;
    if (ModeTime() > longest) SetMode(24);
}

// 0x801BDEA4 (4 bytes)
void CBaseNormalYabu::ExitInhibitPlayerMode() {}

// 0x801BDEA8 (68 bytes)
void CBaseNormalYabu::EnterPointMode() {
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801BDEEC (72 bytes)
void CBaseNormalYabu::AdvancePointMode(float) {
    if (m_animationHasEnded) SetMode(23);
}

// 0x801BDF34 (224 bytes)
void CBaseNormalYabu::ExitPointMode() {
    if (!m_wraithsAreSent) SendWraiths();
    m_wraithsAreSent = 0;
}

// 0x801BE014 (104 bytes)
void CBaseNormalYabu::EnterScreamMode() {
    const float shortest = 2.0f;
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    const float spread = 0.5f;
    m_willDisappear = 1;
    m_hiddenTime = shortest + x_frand__Fff(-spread, spread);
    m_wraithCount = 0;
}

// 0x801BE07C (128 bytes)
void CBaseNormalYabu::AdvanceScreamMode(float) {
    if (m_animationHasEnded) {
        if (++m_roundsDone >= m_rounds) HandleSummonDefeat();
        SetMode(24);
    }
}

// 0x801BE0FC (4 bytes)
void CBaseNormalYabu::ExitScreamMode() {}

// 0x801BE100 (12 bytes)
const CActorModeInfo* CNormalYabu1::CYabuShadowWraith2::ModeTable() const {
    return m_ModeTable__Q36Bosses12CNormalYabu118CYabuShadowWraith2;
}

// 0x801BE10C (12 bytes)
const CActorModeInfoList* CNormalYabu1::CYabuShadowWraith2::ModeHierarchy() const {
    return &m_ModeHierarchy__Q36Bosses12CNormalYabu118CYabuShadowWraith2;
}

// 0x801BE118 (80 bytes)
extern "C" void __dt__Q36Bosses12CNormalYabu118CYabuShadowWraith2Fv(CNormalYabu1::CYabuShadowWraith2* self, int flags) {
    SetMethodTable(self, __vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith);
    destroyPointer(&self->m_yabu, 2);
    __dt__17CBaseShadowWraithFv(self, flags);
}

// 0x801BE168 (136 bytes)
CActor* CNormalYabu1::CYabuShadowWraith2::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CYabuShadowWraith2(name, className, geometryFileName);
}

// 0x801BE1F0 (148 bytes)
int CNormalYabu1::CYabuShadowWraith2::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q36Bosses12CNormalYabu118CYabuShadowWraith2) != 0)
        parsed = 1;
    else if (ParseBaseShadowProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801BE284 (56 bytes)
int CNormalYabu1::CYabuShadowWraith2::EnterPatrolOrNextBestMode() {
    return SetMode(4);
}

// 0x801BE2BC (4 bytes)
void CNormalYabu1::CYabuShadowWraith2::EnterApproachMode() {}

// 0x801BE2C0 (124 bytes)
void CNormalYabu1::CYabuShadowWraith2::AdvanceApproachMode(float) {
    CNormalYabu1* yabu = static_cast<CNormalYabu1*>(m_yabu());
    SetTargets(yabu->m_medallion);
    if (AttemptToAttackActor(yabu->m_medallion)) HandleCause(6, this, BEGIN_FADEOUT_CAUSE_NAME);
}

// 0x801BE33C (112 bytes)
void CNormalYabu1::CYabuShadowWraith2::AdvanceAttackMode(float time) {
    const float visible = 0.05f;
    if (Alpha() < visible)
        End();
    else
        CBaseShadowWraith::AdvanceAttackMode(time);
}

// 0x801BE3AC (48 bytes)
extern "C" void __dt__Q36Bosses12CNormalYabu118CYabuSmallFireballFv(CNormalYabu1::CYabuSmallFireball* self, int flags) {
    SetMethodTable(self, __vt__Q36Bosses12CNormalYabu118CYabuSmallFireball);
    __dt__6CActorFv(self, flags);
}

// 0x801BE3DC (92 bytes)
CActor* CNormalYabu1::CYabuSmallFireball::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CYabuSmallFireball(name, className, geometryFileName);
}

// 0x801BE438 (32 bytes)
void CNormalYabu1::CYabuSmallFireball::Update(float time) {
    CActor::Update(time);
}

// 0x801BE458 (12 bytes)
const CActorModeInfo* CNormalYabu1::ModeTable() const {
    return m_ModeTable__Q26Bosses12CNormalYabu1;
}

// 0x801BE464 (12 bytes)
const CActorModeInfoList* CNormalYabu1::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses12CNormalYabu1;
}

// 0x801BE470 (32 bytes)
void CNormalYabu1::EnterBattleIntro(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).EnterBattleIntroMode();
}

// 0x801BE490 (32 bytes)
void CNormalYabu1::AdvanceBattleIntro(CActor& actor, float time) {
    static_cast<CNormalYabu1&>(actor).AdvanceBattleIntroMode(time);
}

// 0x801BE4B0 (32 bytes)
void CNormalYabu1::ExitBattleIntro(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).ExitBattleIntroMode();
}

// 0x801BE4D0 (32 bytes)
void CNormalYabu1::EnterThrowSmallFireball(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).EnterThrowSmallFireballMode();
}

// 0x801BE4F0 (32 bytes)
void CNormalYabu1::AdvanceThrowSmallFireball(CActor& actor, float time) {
    static_cast<CNormalYabu1&>(actor).AdvanceThrowSmallFireballMode(time);
}

// 0x801BE510 (32 bytes)
void CNormalYabu1::ExitThrowSmallFireball(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).ExitThrowSmallFireballMode();
}

// 0x801BE530 (32 bytes)
void CNormalYabu1::EnterSummonWraithsToSelf(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).EnterSummonWraithsToSelfMode();
}

// 0x801BE550 (32 bytes)
void CNormalYabu1::AdvanceSummonWraithsToSelf(CActor& actor, float time) {
    static_cast<CNormalYabu1&>(actor).AdvanceSummonWraithsToSelfMode(time);
}

// 0x801BE570 (32 bytes)
void CNormalYabu1::ExitSummonWraithsToSelf(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).ExitSummonWraithsToSelfMode();
}

// 0x801BE590 (32 bytes)
void CNormalYabu1::EnterSummonWraithsToSelf2(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).EnterSummonWraithsToSelf2Mode();
}

// 0x801BE5B0 (32 bytes)
void CNormalYabu1::AdvanceSummonWraithsToSelf2(CActor& actor, float time) {
    static_cast<CNormalYabu1&>(actor).AdvanceSummonWraithsToSelf2Mode(time);
}

// 0x801BE5D0 (32 bytes)
void CNormalYabu1::ExitSummonWraithsToSelf2(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).ExitSummonWraithsToSelf2Mode();
}

// 0x801BE5F0 (32 bytes)
void CNormalYabu1::EnterSummonWraiths2(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).EnterSummonWraiths2Mode();
}

// 0x801BE610 (32 bytes)
void CNormalYabu1::AdvanceSummonWraiths2(CActor& actor, float time) {
    static_cast<CNormalYabu1&>(actor).AdvanceSummonWraiths2Mode(time);
}

// 0x801BE630 (32 bytes)
void CNormalYabu1::ExitSummonWraiths2(CActor& actor) {
    static_cast<CNormalYabu1&>(actor).ExitSummonWraiths2Mode();
}

// 0x801BE650 (140 bytes)
extern "C" void __dt__Q26Bosses12CNormalYabu1Fv(CNormalYabu1* self, int flags) {
    SetMethodTable(self, __vt__Q26Bosses12CNormalYabu1);
    destroyPointer(&self->m_secondYabu, 2);
    destroyPointer(&self->m_monster, 2);
    destroyPointer(&self->m_yourMom, 2);
    SetMethodTable(self, __vt__Q26Bosses15CBaseNormalYabu);
    destroyWraiths(&self->m_wraiths, 0);
    SetMethodTable(self, __vt__Q26Bosses9CBaseYabu);
    __dt__13CBossCreatureFv(self, flags);
}

// 0x801BE6DC (96 bytes)
CActor* CNormalYabu1::Make(const char* name, const char* className, const char* geometryFileName) {
    m_pYabu.Link(new CNormalYabu1(name, className, geometryFileName));
    return m_pYabu();
}

// 0x801BE73C (192 bytes)
int CNormalYabu1::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q26Bosses12CNormalYabu1) != 0)
        parsed = 1;
    else if (ParseNormalYabuProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801BE7FC (188 bytes)
void CNormalYabu1::HandleSummonDefeat() {
    HandleCause(6, this, lbl_802825AC.m_text);
    unknown1637 = 1;
    CPlayerFields* player = static_cast<CPlayerFields*>(static_cast<CActor*>(Player(this)));
    if (IsEmptyList(&player->m_inhibitors) != 1) player->HandleMessage(this, 7, 0, 0);
    fn_8019BF50(player, m_pCitadelRegion());
    m_isDefeated = 1;
}

// 0x801BE8B8 (12 bytes)
void CNormalYabu1::HandleEndOfSummonAttack() {
    m_fireballsLeft = 4;
}

// 0x801BE8C4 (84 bytes)
int CNormalYabu1::CanInhibitPlayer() const {
    return Mode(this) != 30 && Mode(this) != 31 && !m_isDefeated;
}

// 0x801BE918 (4 bytes)
void CNormalYabu1::EnterBattleIntroMode() {}

// 0x801BE91C (4 bytes)
void CNormalYabu1::AdvanceBattleIntroMode(float) {}

// 0x801BE920 (4 bytes)
void CNormalYabu1::ExitBattleIntroMode() {}

// 0x801BE924 (124 bytes)
void CNormalYabu1::AdvanceIdleMode(float time) {
    if (m_isDefeated) {
        if (m_defeatTime < 0.0f) m_defeatTime = 0.0f;
        m_defeatTime += time;
        if (m_defeatTime > 3.0f) SetMode(29);
    }
}

// 0x801BE9A0 (52 bytes)
void CNormalYabu1::AdvanceDieMode(float) {
    End();
}

// 0x801BE9D4 (172 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CNormalYabu1::EnterDisappearMode() {
    HideNow();
    if (!m_isDefeated) {
        GetReappearPoint(m_reappearPoint);
    } else {
        m_reappearPoint = Point(m_point);
        m_reappearPoint.y = Position().y;
    }
}

// 0x801BEA80 (280 bytes)
void CNormalYabu1::AdvanceDisappearMode(float time) {
    HideInGround(time);
}

// 0x801BEB98 (212 bytes)
void CNormalYabu1::EnterReappearMode() {
    vector3 position = m_reappearPoint;
    position.y = m_startPosition.y;
    SetPosition(position);
    ChangeAngles(this).y += YawTo(*m_pCitadelRegion());
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
}

// 0x801BEC6C (4 bytes)
void CNormalYabu1::ExitReappearMode() {}

// 0x801BEC70 (88 bytes)
void CNormalYabu1::EnterThrowSmallFireballMode() {
    if (m_throwsLeft < 0) {
        m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
        m_throwsLeft = 2;
    }
}

// 0x801BECC8 (220 bytes)
void CNormalYabu1::AdvanceThrowSmallFireballMode(float) {
    if (m_animationHasEnded) {
        if (--m_throwsLeft > 0) {
            SetMode(0);
            SetMode(28);
        } else {
            m_throwsLeft = -1;
            m_fireballsLeft--;
            SetMode(24);
            if (m_fireballsLeft <= 0 && !m_hasThrownAll) {
                m_hasThrownAll = 1;
                m_summonCount = 3;
            }
        }
    }
}

// 0x801BEDA4 (4 bytes)
void CNormalYabu1::ExitThrowSmallFireballMode() {}

// 0x801BEDA8 (200 bytes)
void CNormalYabu1::EnterSummonWraithsToSelfMode() {
    SendWraiths();
}

// 0x801BEE70 (4 bytes)
void CNormalYabu1::AdvanceSummonWraithsToSelfMode(float) {}

// 0x801BEE74 (4 bytes)
void CNormalYabu1::ExitSummonWraithsToSelfMode() {}

// 0x801BEE78 (4 bytes)
void CNormalYabu1::EnterSummonWraithsToSelf2Mode() {}

// 0x801BEE7C (44 bytes)
void CNormalYabu1::AdvanceSummonWraithsToSelf2Mode(float) {
    if (m_animationHasEnded) TransformIntoMonsterYabu();
}

// 0x801BEEA8 (4 bytes)
void CNormalYabu1::ExitSummonWraithsToSelf2Mode() {}

// 0x801BEEAC (4 bytes)
void CNormalYabu1::EnterSummonWraiths2Mode() {}

// 0x801BEEB0 (72 bytes)
void CNormalYabu1::AdvanceSummonWraiths2Mode(float) {
    if (m_animationHasEnded) SetMode(30);
}

// 0x801BEEF8 (4 bytes)
void CNormalYabu1::ExitSummonWraiths2Mode() {}

// 0x801BEEFC (12 bytes)
const CActorModeInfo* CMonsterYabu::ModeTable() const {
    return m_ModeTable__Q26Bosses12CMonsterYabu;
}

// 0x801BEF08 (12 bytes)
const CActorModeInfoList* CMonsterYabu::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses12CMonsterYabu;
}

// 0x801BEF14 (32 bytes)
void CMonsterYabu::EnterArise(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAriseMode();
}

// 0x801BEF34 (32 bytes)
void CMonsterYabu::AdvanceArise(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAriseMode(time);
}

// 0x801BEF54 (32 bytes)
void CMonsterYabu::ExitArise(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAriseMode();
}

// 0x801BEF74 (32 bytes)
void CMonsterYabu::EnterAttackStab(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAttackStabMode();
}

// 0x801BEF94 (32 bytes)
void CMonsterYabu::AdvanceAttackStab(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAttackStabMode(time);
}

// 0x801BEFB4 (32 bytes)
void CMonsterYabu::ExitAttackStab(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAttackStabMode();
}

// 0x801BEFD4 (32 bytes)
void CMonsterYabu::EnterAttackSlap(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAttackSlapMode();
}

// 0x801BEFF4 (32 bytes)
void CMonsterYabu::AdvanceAttackSlap(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAttackSlapMode(time);
}

// 0x801BF014 (32 bytes)
void CMonsterYabu::ExitAttackSlap(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAttackSlapMode();
}

// 0x801BF034 (32 bytes)
void CMonsterYabu::EnterAttackSwatLeft(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAttackSwatLeftMode();
}

// 0x801BF054 (32 bytes)
void CMonsterYabu::AdvanceAttackSwatLeft(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAttackSwatLeftMode(time);
}

// 0x801BF074 (32 bytes)
void CMonsterYabu::ExitAttackSwatLeft(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAttackSwatLeftMode();
}

// 0x801BF094 (32 bytes)
void CMonsterYabu::EnterAttackSwatRight(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAttackSwatRightMode();
}

// 0x801BF0B4 (32 bytes)
void CMonsterYabu::AdvanceAttackSwatRight(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAttackSwatRightMode(time);
}

// 0x801BF0D4 (32 bytes)
void CMonsterYabu::ExitAttackSwatRight(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAttackSwatRightMode();
}

// 0x801BF0F4 (32 bytes)
void CMonsterYabu::EnterSlapHit(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterSlapHitMode();
}

// 0x801BF114 (32 bytes)
void CMonsterYabu::AdvanceSlapHit(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceSlapHitMode(time);
}

// 0x801BF134 (32 bytes)
void CMonsterYabu::ExitSlapHit(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitSlapHitMode();
}

// 0x801BF154 (32 bytes)
void CMonsterYabu::EnterSlapMiss(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterSlapMissMode();
}

// 0x801BF174 (32 bytes)
void CMonsterYabu::AdvanceSlapMiss(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceSlapMissMode(time);
}

// 0x801BF194 (32 bytes)
void CMonsterYabu::ExitSlapMiss(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitSlapMissMode();
}

// 0x801BF1B4 (32 bytes)
void CMonsterYabu::EnterHitInFace(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterHitInFaceMode();
}

// 0x801BF1D4 (32 bytes)
void CMonsterYabu::AdvanceHitInFace(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceHitInFaceMode(time);
}

// 0x801BF1F4 (32 bytes)
void CMonsterYabu::ExitHitInFace(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitHitInFaceMode();
}

// 0x801BF214 (32 bytes)
void CMonsterYabu::EnterHitInAss(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterHitInAssMode();
}

// 0x801BF234 (32 bytes)
void CMonsterYabu::AdvanceHitInAss(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceHitInAssMode(time);
}

// 0x801BF254 (32 bytes)
void CMonsterYabu::ExitHitInAss(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitHitInAssMode();
}

// 0x801BF274 (32 bytes)
void CMonsterYabu::EnterOnBack(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterOnBackMode();
}

// 0x801BF294 (32 bytes)
void CMonsterYabu::AdvanceOnBack(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceOnBackMode(time);
}

// 0x801BF2B4 (32 bytes)
void CMonsterYabu::ExitOnBack(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitOnBackMode();
}

// 0x801BF2D4 (32 bytes)
void CMonsterYabu::EnterHitReaction(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterHitReactionMode();
}

// 0x801BF2F4 (32 bytes)
void CMonsterYabu::AdvanceHitReaction(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceHitReactionMode(time);
}

// 0x801BF314 (32 bytes)
void CMonsterYabu::ExitHitReaction(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitHitReactionMode();
}

// 0x801BF334 (32 bytes)
void CMonsterYabu::EnterAttackJump(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAttackJumpMode();
}

// 0x801BF354 (32 bytes)
void CMonsterYabu::AdvanceAttackJump(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAttackJumpMode(time);
}

// 0x801BF374 (32 bytes)
void CMonsterYabu::ExitAttackJump(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAttackJumpMode();
}

// 0x801BF394 (32 bytes)
void CMonsterYabu::EnterAttackLand(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAttackLandMode();
}

// 0x801BF3B4 (32 bytes)
void CMonsterYabu::AdvanceAttackLand(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAttackLandMode(time);
}

// 0x801BF3D4 (32 bytes)
void CMonsterYabu::ExitAttackLand(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAttackLandMode();
}

// 0x801BF3F4 (32 bytes)
void CMonsterYabu::EnterAttackInhale(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAttackInhaleMode();
}

// 0x801BF414 (32 bytes)
void CMonsterYabu::AdvanceAttackInhale(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAttackInhaleMode(time);
}

// 0x801BF434 (32 bytes)
void CMonsterYabu::ExitAttackInhale(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAttackInhaleMode();
}

// 0x801BF454 (32 bytes)
void CMonsterYabu::EnterAttackFireBreathe(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterAttackFireBreatheMode();
}

// 0x801BF474 (32 bytes)
void CMonsterYabu::AdvanceAttackFireBreathe(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceAttackFireBreatheMode(time);
}

// 0x801BF494 (32 bytes)
void CMonsterYabu::ExitAttackFireBreathe(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitAttackFireBreatheMode();
}

// 0x801BF4B4 (32 bytes)
void CMonsterYabu::EnterJumpTurn(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).EnterJumpTurnMode();
}

// 0x801BF4D4 (32 bytes)
void CMonsterYabu::AdvanceJumpTurn(CActor& actor, float time) {
    static_cast<CMonsterYabu&>(actor).AdvanceJumpTurnMode(time);
}

// 0x801BF4F4 (32 bytes)
void CMonsterYabu::ExitJumpTurn(CActor& actor) {
    static_cast<CMonsterYabu&>(actor).ExitJumpTurnMode();
}

// 0x801BF514 (92 bytes)
extern "C" void __dt__Q26Bosses12CMonsterYabuFv(CMonsterYabu* self, int flags) {
    SetMethodTable(self, __vt__Q26Bosses12CMonsterYabu);
    destroyPointer(&self->m_playerAngle.m_actor, 2);
    SetMethodTable(self, __vt__Q26Bosses9CBaseYabu);
    __dt__13CBossCreatureFv(self, flags);
}

// 0x801BF570 (72 bytes)
CActor* CMonsterYabu::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CMonsterYabu(name, className, geometryFileName);
}

// 0x801BF5B8 (148 bytes)
int CMonsterYabu::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q26Bosses12CMonsterYabu) != 0)
        parsed = 1;
    else if (ParseBaseYabuProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801BF64C (92 bytes)
void CMonsterYabu::HandleAllResourcesLoaded(CGeometry* geometry) {
    CCreature::HandleAllResourcesLoaded(geometry);
    InitializeBoneOverride__6CActorCFiPFPC7matrix4PC7matrix4RC7vector3iPv_RC7matrix4Pvi(this, 6, HeadTrackCallBack, this, 0);
    m_mouth = FindHotPointIndex__14CActorTypeInfoCFPCc(m_typeInfo, INHALE);
}

// 0x801BF6A8 (176 bytes)
void CMonsterYabu::HandleEndOfAnimationOverlay() {
    if (ModeId() == 7) {
        if (m_flankTimer > 2.5f) {
            m_overlay.Set(0);
        } else {
            SetMode(0);
            SetMode(7);
        }
    }
}

// 0x801BF758 (8 bytes)
int CMonsterYabu::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801BF760 (60 bytes)
void CMonsterYabu::HandleCollisionWithPlayer(CActor& player, const CCollision& collision) {
    if (ModeId() != 32) CCreature::HandleCollisionWithPlayer(player, collision);
}

// 0x801BF79C (48 bytes)
int CMonsterYabu::IsAbleToLeaveStunModeToEnter(int mode) const {
    if (m_AllCreaturesAreBrainDead__9CCreature) return 0;
    return mode == 31 || mode == 34;
}

// 0x801BF7CC (216 bytes)
int CMonsterYabu::AttemptSlapAttack(float maximumAngle) {
    return TryRangedAttack(maximumAngle);
}

// 0x801BF8A4 (180 bytes)
int CMonsterYabu::AttemptStabAttack() {
    return TryCloseAttack();
}

// 0x801BF958 (68 bytes)
float CMonsterYabu::TurningSpeed() const {
    return ValueNow(m_turningSpeeds);
}

// 0x801BF99C (52 bytes)
// Name INFERRED (not recovered): describes what the code does.
float CMonsterYabu::MovingSpeed() const {
    return ModeId() == 7 ? 3.5f : 5.5f;
}

// 0x801BF9D0 (32 bytes)
void CMonsterYabu::EnterIdleMode() {
    ResetTargets();
}

// 0x801BF9F0 (4 bytes)
void CMonsterYabu::AdvanceIdleMode(float) {}

// 0x801BF9F4 (4 bytes)
void CMonsterYabu::ExitIdleMode() {}

// 0x801BF9F8 (64 bytes)
void CMonsterYabu::EnterApproachMode() {
    SetTargets(Player(this));
}

// 0x801BFA38 (44 bytes)
void CMonsterYabu::ExitApproachMode() {
    SetAnimationMultiplier(1.0f, 1);
}

// 0x801BFA64 (80 bytes)
void CMonsterYabu::EnterFlankMode() {
    if (m_flankTimer < 0.0f) {
        m_flankTimer = 0.0f;
        unknown1684 = 8;
    }
    PlayAnimationOverlay__9CCreatureFQ226CCreatureAnimationOverlays6IdTypefQ24Anim9ePlayMode(this, 8, 1.0f, 1);
}

// 0x801BFAB4 (44 bytes)
void CMonsterYabu::ExitFlankMode() {
    SetAnimationMultiplier(1.0f, 1);
}

// 0x801BFAE0 (28 bytes)
void CMonsterYabu::EnterStunnedMode() {
    Clear(unknown1168);
}

// 0x801BFAFC (160 bytes)
void CMonsterYabu::AdvanceStunnedMode(float) {
    if (ModeTime() > ValueNow(m_stunnedTimes)) {
        m_wasInterrupted = 1;
        SetMode(34);
    }
}

// 0x801BFB9C (4 bytes)
void CMonsterYabu::ExitStunnedMode() {}

// 0x801BFBA0 (4 bytes)
void CMonsterYabu::EnterRecoverMode() {}

// 0x801BFBA4 (72 bytes)
void CMonsterYabu::AdvanceRecoverMode(float) {
    if (m_animationHasEnded) SetMode(24);
}

// 0x801BFBEC (12 bytes)
void CMonsterYabu::ExitRecoverMode() {
    m_hitCount = 0;
}

// 0x801BFBF8 (4 bytes)
void CMonsterYabu::EnterTauntMode() {}

// 0x801BFBFC (72 bytes)
void CMonsterYabu::AdvanceTauntMode(float) {
    if (m_animationHasEnded) SetMode(1);
}

// 0x801BFC44 (4 bytes)
void CMonsterYabu::ExitTauntMode() {}

// 0x801BFC48 (80 bytes)
void CMonsterYabu::EnterDieMode() {
    TurnOffCollisionWithPlayer(0.0f);
    CCreature::EnterDieMode();
}

// 0x801BFC98 (4 bytes)
void CMonsterYabu::EnterAriseMode() {}

// 0x801BFC9C (72 bytes)
void CMonsterYabu::AdvanceAriseMode(float) {
    if (m_animationHasEnded) SetMode(4);
}

// 0x801BFCE4 (32 bytes)
void CMonsterYabu::EnterAttackStabMode() {
    ResetTargets();
}

// 0x801BFD04 (72 bytes)
void CMonsterYabu::AdvanceAttackStabMode(float) {
    if (m_animationHasEnded) SetMode(4);
}

// 0x801BFD4C (116 bytes)
void CMonsterYabu::ExitAttackStabMode() {
    m_stabPeriod.Restart();
}

// 0x801BFDC0 (32 bytes)
void CMonsterYabu::EnterAttackSlapMode() {
    ResetTargets();
}

// 0x801BFDE0 (140 bytes)
void CMonsterYabu::AdvanceAttackSlapMode(float) {
    if (m_animationHasEnded) {
        int mode = HitStunLeft(Player(this)) > 0.0f ? 28 : 29;
        SetMode(mode);
    }
}

// 0x801BFE6C (116 bytes)
void CMonsterYabu::ExitAttackSlapMode() {
    m_slapPeriod.Restart();
}

// 0x801BFEE0 (32 bytes)
void CMonsterYabu::EnterAttackSwatLeftMode() {
    ResetTargets();
}

// 0x801BFF00 (72 bytes)
void CMonsterYabu::AdvanceAttackSwatLeftMode(float) {
    if (m_animationHasEnded) SetMode(4);
}

// 0x801BFF48 (4 bytes)
void CMonsterYabu::ExitAttackSwatLeftMode() {}

// 0x801BFF4C (32 bytes)
void CMonsterYabu::EnterAttackSwatRightMode() {
    ResetTargets();
}

// 0x801BFF6C (72 bytes)
void CMonsterYabu::AdvanceAttackSwatRightMode(float) {
    if (m_animationHasEnded) SetMode(4);
}

// 0x801BFFB4 (4 bytes)
void CMonsterYabu::ExitAttackSwatRightMode() {}

// 0x801BFFB8 (4 bytes)
void CMonsterYabu::ExitAttackJumpMode() {}

// 0x801BFFBC (72 bytes)
void CMonsterYabu::EnterAttackLandMode() {
    ResetTargets();
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801C0004 (136 bytes)
void CMonsterYabu::AdvanceAttackLandMode(float) {
    const float chaseTime = 0.2f;
    if (ModeTime() > chaseTime) m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    if (m_animationHasEnded) SetMode(4);
}

// 0x801C008C (108 bytes)
void CMonsterYabu::ExitAttackLandMode() {
    if (HealthOf(this) < 2.0f) m_isAlmostDead = 1;
    TurnOnCollisionWithPlayer();
}

// 0x801C00F8 (68 bytes)
void CMonsterYabu::EnterAttackInhaleMode() {
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801C013C (72 bytes)
void CMonsterYabu::AdvanceAttackInhaleMode(float) {
    if (m_animationHasEnded) SetMode(27);
}

// 0x801C0184 (4 bytes)
void CMonsterYabu::ExitAttackInhaleMode() {}

// 0x801C0188 (4 bytes)
void CMonsterYabu::EnterAttackFireBreatheMode() {}

// 0x801C018C (132 bytes)
void CMonsterYabu::AdvanceAttackFireBreatheMode(float) {
    if (m_animationHasEnded) {
        if (m_repeats > 0) {
            m_repeats--;
            SetMode(26);
        } else {
            m_repeats = -1;
            SetMode(4);
        }
    }
}

// 0x801C0210 (116 bytes)
void CMonsterYabu::ExitAttackFireBreatheMode() {
    m_firePeriod.Restart();
}

// 0x801C0284 (4 bytes)
void CMonsterYabu::EnterSlapHitMode() {}

// 0x801C0288 (72 bytes)
void CMonsterYabu::AdvanceSlapHitMode(float) {
    if (m_animationHasEnded) SetMode(4);
}

// 0x801C02D0 (4 bytes)
void CMonsterYabu::ExitSlapHitMode() {}

// 0x801C02D4 (112 bytes)
void CMonsterYabu::EnterSlapMissMode() {
    ResetTargets();
    SetAnimationMultiplier(ValueNow(m_animationSpeeds), 1);
}

// 0x801C0344 (44 bytes)
void CMonsterYabu::ExitSlapMissMode() {
    SetAnimationMultiplier(1.0f, 1);
}

// 0x801C0370 (32 bytes)
void CMonsterYabu::EnterHitInFaceMode() {
    ResetTargets();
}

// 0x801C0390 (72 bytes)
void CMonsterYabu::AdvanceHitInFaceMode(float) {
    if (m_animationHasEnded) SetMode(8);
}

// 0x801C03D8 (4 bytes)
void CMonsterYabu::ExitHitInFaceMode() {}

// 0x801C03DC (4 bytes)
void CMonsterYabu::EnterHitInAssMode() {}

// 0x801C03E0 (72 bytes)
void CMonsterYabu::AdvanceHitInAssMode(float) {
    if (m_animationHasEnded) SetMode(32);
}

// 0x801C0428 (4 bytes)
void CMonsterYabu::ExitHitInAssMode() {}

// 0x801C042C (4 bytes)
void CMonsterYabu::EnterOnBackMode() {}

// 0x801C0430 (152 bytes)
void CMonsterYabu::AdvanceOnBackMode(float) {
    if (ModeTime() > ValueNow(m_waitTimes)) SetMode(12);
}

// 0x801C04C8 (4 bytes)
void CMonsterYabu::ExitOnBackMode() {}

// 0x801C04CC (16 bytes)
void CMonsterYabu::EnterHitReactionMode() {
    m_hitCount++;
}

// 0x801C04DC (72 bytes)
void CMonsterYabu::AdvanceHitReactionMode(float) {
    if (m_animationHasEnded) SetMode(12);
}

// 0x801C0524 (84 bytes)
void CMonsterYabu::ExitJumpTurnMode() {
    SetAnimationMultiplier(1.0f, 1);
    m_speedMultiplier = 1.0f;
    UseGroundInfo__6CActorFi(this, 0);
    m_isCharging = 0;
}

// 0x801C0578 (4 bytes)
void CMonsterYabu::ExitHitReactionMode() {}

// 0x801C057C (80 bytes)
extern "C" void __dt__Q36Bosses12CNormalYabu216CYabuBigFireballFv(CNormalYabu2::CYabuBigFireball* self, int flags) {
    SetMethodTable(self, __vt__Q36Bosses12CNormalYabu216CYabuBigFireball);
    destroyPointer(&self->m_yabu, 2);
    __dt__9CCreatureFv(self, flags);
}

// Of the separate copy of the constructor of CYabuBigFireball, which the original linker removed
extern "C" const float lbl_80282DFC = 0.0f;

// 0x801C05CC (148 bytes)
CActor* CNormalYabu2::CYabuBigFireball::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CYabuBigFireball(name, className, geometryFileName);
}

// 0x801C0660 (144 bytes)
void CNormalYabu2::CYabuBigFireball::Setup() {
    CCreature::Setup();
    unknown1192 = -1.0f;
    m_player = Player(this);
    m_goal = Player(this)->Position();
    m_alsoIgnores |= 0x140;
    AddPublicSetting((PublicSettingType)0x80000);
}

// 0x801C06F0 (8 bytes)
int CNormalYabu2::CYabuBigFireball::BounceAndDamagePlayerOnCollision() const {
    return 0;
}

// 0x801C06F8 (152 bytes)
float CNormalYabu2::CYabuBigFireball::MovingSpeed() const {
    const float speed = 7.0f;
    const CNormalYabu2* yabu = static_cast<const CNormalYabu2*>(m_yabu());
    if (yabu && yabu->m_pillars.IsEmpty() && HealthOf(yabu) == 1.0f && m_isHitBack) return speed;
    return CCreature::MovingSpeed();
}

// 0x801C0790 (12 bytes)
const CActorModeInfo* CNormalYabu2::ModeTable() const {
    return m_ModeTable__Q26Bosses12CNormalYabu2;
}

// 0x801C079C (12 bytes)
const CActorModeInfoList* CNormalYabu2::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses12CNormalYabu2;
}

// 0x801C07A8 (32 bytes)
void CNormalYabu2::EnterMissingAmulet(CActor& actor) {
    static_cast<CNormalYabu2&>(actor).EnterMissingAmuletMode();
}

// 0x801C07C8 (32 bytes)
void CNormalYabu2::AdvanceMissingAmulet(CActor& actor, float time) {
    static_cast<CNormalYabu2&>(actor).AdvanceMissingAmuletMode(time);
}

// 0x801C07E8 (32 bytes)
void CNormalYabu2::ExitMissingAmulet(CActor& actor) {
    static_cast<CNormalYabu2&>(actor).ExitMissingAmuletMode();
}

// 0x801C0808 (32 bytes)
void CNormalYabu2::EnterThrowBigFireball(CActor& actor) {
    static_cast<CNormalYabu2&>(actor).EnterThrowBigFireballMode();
}

// 0x801C0828 (32 bytes)
void CNormalYabu2::AdvanceThrowBigFireball(CActor& actor, float time) {
    static_cast<CNormalYabu2&>(actor).AdvanceThrowBigFireballMode(time);
}

// 0x801C0848 (32 bytes)
void CNormalYabu2::ExitThrowBigFireball(CActor& actor) {
    static_cast<CNormalYabu2&>(actor).ExitThrowBigFireballMode();
}

// 0x801C0868 (32 bytes)
void CNormalYabu2::EnterSummonColumn(CActor& actor) {
    static_cast<CNormalYabu2&>(actor).EnterSummonColumnMode();
}

// 0x801C0888 (32 bytes)
void CNormalYabu2::AdvanceSummonColumn(CActor& actor, float time) {
    static_cast<CNormalYabu2&>(actor).AdvanceSummonColumnMode(time);
}

// 0x801C08A8 (32 bytes)
void CNormalYabu2::ExitSummonColumn(CActor& actor) {
    static_cast<CNormalYabu2&>(actor).ExitSummonColumnMode();
}

// 0x801C08C8 (32 bytes)
void CNormalYabu2::EnterDeathReaction(CActor& actor) {
    static_cast<CNormalYabu2&>(actor).EnterDeathReactionMode();
}

// 0x801C08E8 (32 bytes)
void CNormalYabu2::AdvanceDeathReaction(CActor& actor, float time) {
    static_cast<CNormalYabu2&>(actor).AdvanceDeathReactionMode(time);
}

// 0x801C0908 (32 bytes)
void CNormalYabu2::ExitDeathReaction(CActor& actor) {
    static_cast<CNormalYabu2&>(actor).ExitDeathReactionMode();
}

// 0x801C0928 (128 bytes)
extern "C" void __dt__Q26Bosses12CNormalYabu2Fv(CNormalYabu2* self, int flags) {
    SetMethodTable(self, __vt__Q26Bosses12CNormalYabu2);
    destroyPointer(&self->m_fireball, 2);
    destroyPillars(&self->m_pillars, 2);
    SetMethodTable(self, __vt__Q26Bosses15CBaseNormalYabu);
    destroyWraiths(&self->m_wraiths, 0);
    SetMethodTable(self, __vt__Q26Bosses9CBaseYabu);
    __dt__13CBossCreatureFv(self, flags);
}

// 0x801C09A8 (72 bytes)
CActor* CNormalYabu2::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CNormalYabu2(name, className, geometryFileName);
}

// 0x801C09F0 (192 bytes)
int CNormalYabu2::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q26Bosses12CNormalYabu2) != 0)
        parsed = 1;
    else if (ParseNormalYabuProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801C0AB0 (84 bytes)
void CNormalYabu2::HandleSpawnedActor(CActor& spawned) {
    CActor::HandleSpawnedActor(spawned);
    if (x_strcmp__FPCcT0(BIG_FIREBALL, spawned.m_name) == 0) m_fireball.Link(&spawned);
}

// 0x801C0B04 (64 bytes)
int CNormalYabu2::CanInhibitPlayer() const {
    return m_pillars.IsEmpty() && ModeId() != 28;
}

// 0x801C0B44 (24 bytes)
void CNormalYabu2::HandleSummonDefeat() {
    m_makesWraiths = 0;
    m_usesPillars = 1;
    m_waitsForWraiths = 0;
}

// 0x801C0B5C (4 bytes)
void CNormalYabu2::HandleEndOfSummonAttack() {}

// 0x801C0B60 (108 bytes)
int CNormalYabu2::AllYabuSpawnDead() const {
    return m_waitsForWraiths && HasNoWraiths();
}

// 0x801C0BCC (4 bytes)
void CNormalYabu2::EnterMissingAmuletMode() {}

// 0x801C0BD0 (72 bytes)
void CNormalYabu2::AdvanceMissingAmuletMode(float) {
    if (m_animationHasEnded) SetMode(1);
}

// 0x801C0C18 (4 bytes)
void CNormalYabu2::ExitMissingAmuletMode() {}

// 0x801C0C1C (72 bytes)
void CNormalYabu2::AdvanceSummonWraithsMode(float) {
    if (m_animationHasEnded) SetMode(29);
}

// 0x801C0C64 (72 bytes)
void CNormalYabu2::AdvancePointMode(float) {
    if (m_animationHasEnded) SetMode(23);
}

// 0x801C0CAC (160 bytes)
void CNormalYabu2::AdvanceIdleMode(float) {
    const float shortest = 2.0f;
    if (!m_missesAmulet && ModeTime() > shortest) {
        if (m_makesWraiths)
            SetMode(21);
        else
            SetMode(28);
    }
}

// 0x801C0D4C (104 bytes)
void CNormalYabu2::AdvanceScreamMode(float) {
    if (m_animationHasEnded) {
        HandleSummonDefeat();
        SetMode(28);
    }
}

// 0x801C0DB4 (168 bytes)
void CNormalYabu2::EnterDisappearMode() {
    if (!m_waitsForWraiths && m_pillarIsRaised) {
        CPillars& pillars = m_pillars;
        if (!pillars.IsEmpty()) {
            pillars.Erase(m_pillar);
            m_pillar = pillars.m_last;
        }
    }
    m_collidesWith &= ~2;
    HideNow();
}

// 0x801C0E5C (280 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CNormalYabu2::AdvanceDisappearMode(float time) {
    HideInGround(time);
}

// 0x801C0F74 (172 bytes)
void CNormalYabu2::AdvanceReappearMode(float) {
    if (m_animationHasEnded) {
        if (m_missesAmulet)
            SetMode(27);
        else if (m_pillars.IsEmpty())
            SetMode(28);
        else if (m_waitsForWraiths)
            SetMode(20);
        else
            SetMode(29);
    }
}

// 0x801C1020 (4 bytes)
void CNormalYabu2::ExitReappearMode() {}

// 0x801C1024 (80 bytes)
void CNormalYabu2::EnterThrowBigFireballMode() {
    m_fireball.Link(0);
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801C1074 (72 bytes)
void CNormalYabu2::AdvanceThrowBigFireballMode(float) {
    if (m_animationHasEnded) SetMode(23);
}

// 0x801C10BC (4 bytes)
void CNormalYabu2::ExitThrowBigFireballMode() {}

// 0x801C10C0 (40 bytes)
void CNormalYabu2::EnterSummonColumnMode() {
    m_pillarIsRaised = 1;
    ResetTargets();
}

// 0x801C10E8 (96 bytes)
void CNormalYabu2::AdvanceSummonColumnMode(float) {
    if (m_animationHasEnded)
        SetMode(1);
    else if (m_usesPillars)
        PushPlayerFromPillar();
}

// 0x801C1148 (4 bytes)
void CNormalYabu2::ExitSummonColumnMode() {}

// 0x801C114C (4 bytes)
void CNormalYabu2::EnterDeathReactionMode() {}

// 0x801C1150 (4 bytes)
void CNormalYabu2::AdvanceDeathReactionMode(float) {}

// 0x801C1154 (4 bytes)
void CNormalYabu2::ExitDeathReactionMode() {}

}

// 0x801C1158 (44 bytes)
extern "C" void fn_801C1158() {
    Bosses::fn_801BCA50(1, 0xFFFF);
}

// 0x801C1184 (44 bytes)
extern "C" void fn_801C1184() {
    Bosses::fn_801BCA50(0, 0xFFFF);
}
