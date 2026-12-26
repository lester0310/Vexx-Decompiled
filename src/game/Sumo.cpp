// Vexx (GJXP51) - The boss Sumo: a wrestler to push out of the ring, in two forms
// Range: 0x801B0C6C - 0x801B5D88 (20764 bytes, 181 functions). The original file is Sumo.cpp; its name and the classes are from the PS2 build.
// Built with -mps-float. Owns .rodata 0x8028164C-0x80281F48, .data 0x802A7BD8-0x802A7C38 and .bss 0x8031EADC-0x8031EAFC.
//
// The PS2 build has the functions in the order of the source file. Retail has the large ones first; the others follow in that order.
#include "game/creature_bosses.hpp"

// INFERRED: the names
class CDamageInfo {
public:
    float m_amount;  // 0
};
class CHistories;
class CGame {
public:
    char unknown0[176];
    CHistories* m_histories;  // 176: the numbers that the saved game keeps
};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_8028164C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80281678[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80281694[] = "Filename not saved in release builds.";
extern const char lbl_802816BC[] = "";

extern "C" {
extern const void* const __vt__Q26Bosses5CSumo[];
extern const void* const __vt__Q26Bosses6CSumo1[];
extern const CActorModeInfo m_ModeTable__Q26Bosses5CSumo[];
extern const CActorModeInfo m_ModeTable__Q26Bosses6CSumo1[];
extern const CActorModeInfo m_ModeTable__Q26Bosses6CSumo2[];
extern const CActorModeInfoList m_ModeHierarchy__9CCreature;  // the modes of CCreature
extern const float lbl_80281F48;
extern const float lbl_802831A4;  // 0.5
extern const char GameHistory__13ResourceNames[];  // "$\Data\History\Game.hst"
extern int m_AllCreaturesAreBrainDead__9CCreature;
extern CGame* _g_JinxedGame;
int x_strcmp__FPCcT0(const char*, const char*);
unsigned int FindHistoryItem__10CHistoriesCFPCcUs(const CHistories*, const char* fileName, unsigned short number);
int HistoryItemValue__5CGameFUi(CGame*, unsigned int item);
void SetHistoryItem__5CGameFUiiiiiP6CLevel(CGame*, unsigned int item, int value, int, int, int, CLevel*);
float SignedDistanceToBoundary__7CRegionCFRC7vector3(const CRegion*, const vector3& position);  // negative inside
void UseStep__6CActorFi(CActor*, int);
void SetMass__13CBasicPhysicsFf(CBasicPhysics*, float mass);
int IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(const CActor* player);  // is its mode one of 38 to 40?
void fn_80195D54(CActor* player, CActor* holder, int);
void HandleKnocked__13CPlayerObjectFv(CActor* player);
void fn_802256C0(CActor**);  // the next actor of the level
const int& maxInt(const int& a, const int& b) __asm__("fn_80225DFC");
void destroyPointer(ActorRef*, int) __asm__("_._t8safe_ptr1Z6CActor");
void __dt__13CBossCreatureFv(CBossCreature* self, int flags);  // the destructor of CBossCreature
}

// An object with a constructor that many source files have, from a shared header. INFERRED: everything but the 0 in its second word (lbl_8031EAF8).
struct StaticObject {
    int unknown0;
    int m_value;
};
static StaticObject staticObject;

namespace Bosses {

// The items of the file Game.hst that count the fight. INFERRED: the names
enum {
    kSumoRounds = 53,
    kSumoRoundsWon = 54,   // by the player
    kSumoRoundsLost = 55,
    kSumoRingEntered = 127
};
const unsigned int kNoActions = 0, kAllActions = 0x7FFFFFFF;

inline unsigned int HistoryItem(CGame* game, unsigned short number) {
    return FindHistoryItem__10CHistoriesCFPCcUs(game->m_histories, GameHistory__13ResourceNames, number);
}
inline int History(unsigned short number) {
    CGame* game = _g_JinxedGame;
    return HistoryItemValue__5CGameFUi(game, HistoryItem(game, number));
}
inline void SetHistory(unsigned short number, int value) {
    CGame* game = _g_JinxedGame;
    SetHistoryItem__5CGameFUiiiiiP6CLevel(game, HistoryItem(game, number), value, 0, 0, 1, 0);
}
inline void CountInHistory(unsigned short number) { SetHistory(number, History(number) + 1); }

inline void AllowActions(CActor* player, unsigned int actions) { static_cast<CAttackingPlayer*>(player)->m_allowedActions = actions; }
inline vector3& EditVelocity(CActor* actor) {
    if (!actor->m_physics) actor->AddPhysics();
    return actor->m_physics->m_velocity;
}
inline float Mass(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_mass : 0.0f; }
inline void SetMass(CActor* actor, float mass) {
    if (!actor->m_physics) actor->AddPhysics();
    SetMass__13CBasicPhysicsFf(actor->m_physics, mass);
}
inline bool NormalizeAll(vector3& v) {
    float lengthSquared = v.LengthSquared();
    bool valid = lengthSquared >= 1e-25f;
    if (valid) v *= x_1oversqrt__Ff(lengthSquared);
    return valid;
}

// The name is from the PS2 build, although the text is another one.
// Retail aligns the .data of this file to 8 bytes, but the compiler gives this object only 4.
static const char* SUMO_SCORE __attribute__((aligned(8))) = "RoundStarted";

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses5CSumo = {m_ModeTable__Q26Bosses5CSumo, &m_ModeHierarchy__9CCreature};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses5CSumo[] = {
    {19, "Flinch", CSumo::EnterFlinch, CSumo::AdvanceFlinch, CSumo::ExitFlinch, 0, 0, 0},
    {20, "ComeOn", CSumo::EnterComeOn, CSumo::AdvanceComeOn, CSumo::ExitComeOn, 0, 0, 0},
    {21, "PreAttack", CSumo::EnterPreAttack, CSumo::AdvancePreAttack, CSumo::ExitPreAttack, 0, 0, 0},
    {22, "Presummon", CSumo::EnterPresummon, CSumo::AdvancePresummon, CSumo::ExitPresummon, 0, 0, 0},
    {23, "Knockout3", CSumo::EnterKnockout3, CSumo::AdvanceKnockout3, CSumo::ExitKnockout3, 0, 0, 0},
    {24, "BellyBounce", CSumo::EnterBellyBounce, CSumo::AdvanceBellyBounce, CSumo::ExitBellyBounce, 0, 0, 0},
    {25, "Laugh", CSumo::EnterLaugh, CSumo::AdvanceLaugh, CSumo::ExitLaugh, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__Q26Bosses5CSumo[] = {
    {"btfl", 13, 1524, 0},
    {"rtfl", 13, 1528, 0},
    {"btfs", 13, 1540, 0},
    {"rtfs", 13, 1544, 0},
    {"ims", 13, 1424, 0},
    {"sak1", 13, 1428, 0},
    {"sak2", 13, 1432, 0},
    {"its", 13, 1440, &lbl_80281F48},
    {"tsak1", 13, 1444, &lbl_80281F48},
    {"tsak2", 13, 1448, &lbl_80281F48},
    {"idas", 13, 1456, 0},
    {"dasafk", 13, 1460, 0},
    {"dasask", 13, 1464, 0},
    {"dapbbm", 13, 1476, 0},
    {"oasnbm", 13, 1480, 0},
    {0, 0, 0, 0},
};

// 0x801B0C6C (248 bytes)
CSumo::CSumo(const char* name, const char* className, const char* geometryFileName)
    : CBossCreature(name, className, geometryFileName) {
    m_savedMass = 0.0f;
    m_escapeChance = 0;
    m_dashPeriod.m_period = 0.0f;
    m_dashPeriod.m_variation = 0.0f;
    m_summonPeriod.m_period = 0.0f;
    m_summonPeriod.m_variation = 0.0f;
    m_movingSpeeds[0] = 0.0f;
    m_movingSpeeds[1] = 0.0f;
    m_movingSpeeds[2] = 0.0f;
    m_turningSpeeds[0] = 0.0f;
    m_turningSpeeds[1] = 0.0f;
    m_turningSpeeds[2] = 0.0f;
    m_dashSpeeds[0] = 0.0f;
    m_dashSpeeds[1] = 0.0f;
    m_dashSpeeds[2] = 0.0f;
    m_dashBounceBackScale = 0.0f;
    m_playerHasEntered = 0;
    m_nudgeInRing = 0.0f;
    m_hasFixedNudges = 1;
}

// 0x801B0D64 (376 bytes)
void CSumo::InitializeData() {
    m_ring.Link(0);
    m_isFighting = 0;
    m_playerIsInRing = 0;
    m_canBePushedOut = 0;
    m_hasHitPlayer = 0;
    m_tauntsBeforeApproach = 0;
    m_roundIsLost = 0;
    m_isInRing = 1;
    m_canBellyBounce = 1;
    m_timeSinceBounce = -1.0f;
    Clear(m_dashTarget);
    m_comeOnPeriod.m_period = 7.0f;
    m_comeOnPeriod.m_variation = 2.0f;
    m_playerAngle.m_actor.Link(this);
    m_dashPeriod.Restart();
    m_summonPeriod.Restart();
    m_comeOnPeriod.Restart();
    AssignMovementAttributes();
}

// 0x801B0EDC (688 bytes)
void CSumo::Update(float time) {
    if (!Player(this)) return;
    if (m_AllCreaturesAreBrainDead__9CCreature) {
        CActor::Update(time);
        return;
    }
    CCreature* player = Player(this);
    if (IsDead(player)) {
        CCreature::Update(time);
        return;
    }
    if (m_ring.IsEmpty()) {
        int count = RegionCountOf(this);
        for (int i = 0; i < count; i++) {
            CActor* region = Region__6CActorCFi(this, i);
            if (region && x_strcmp__FPCcT0("RingBounds", region->m_name) == 0) {
                m_ring.Link(region);
                break;
            }
        }
    }
    m_playerAngle.Forget();
    if (m_timeSinceBounce >= 0.0f) {
        if (m_timeSinceBounce > 0.5f) {
            AllowActions(player, kAllActions);
            m_timeSinceBounce = -1.0f;
        } else {
            m_timeSinceBounce += time;
        }
    }
    m_nudgeScale = 0.0f;
    m_nudgeScaleRate = 0.0f;
    if (m_isFighting) {
        if ((ModeNumber(this) == 4 || ModeNumber(this) == 21) && (IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(player) || IgnorePlayerOutsideOfRing())) {
            SetModeLocked(this, 0);
            SetMode(2);
        }
        m_dashPeriod.Advance(time);
        m_summonPeriod.Advance(time);
        m_comeOnPeriod.Advance(time);
    }
    MoveTowardsTarget(time);
    TurnTowardsTarget(time);
    CCreature::Update(time);
}

// 0x801B118C (256 bytes)
void CSumo::End() {
    if (ModeId() == 23) EndRound(0, 1);
    SetHistory(kSumoRounds, 0);
    SetHistory(kSumoRoundsWon, 0);
    SetHistory(kSumoRoundsLost, 0);
    CActor::End();
}

// 0x801B128C (292 bytes)
void CSumo::HandleCollisionWithPlayer(CActor& player, const CCollision&) {
    if (!m_ring()) return;
    if (!m_isFighting) return;
    int mode = ModeId();
    if ((mode == 24 || mode == 5) && m_playerAngle.Angle() < 1.0471976f) {
        if (mode == 5) {
            m_playerBounceBackScale = m_dashBounceBackScale;
            BouncePlayer();
            m_playerBounceBackScale = 1.0f;
        } else {
            BouncePlayer();
        }
        AllowActions(Player(this), kNoActions);
        m_timeSinceBounce = 0.0f;
    }
    EnterModeAfterCollisionWithPlayer(player);
}

// More than 120 degrees from the direction of the view
inline int CSumo::PlayerIsBehind() const {
    float angle = m_playerAngle.Angle();
    int isBehind = 0;
    if (angle > 2.0943952f && angle < 4.1887903f) isBehind = 1;
    return isBehind;
}

// 0x801B13B0 (660 bytes): a hit from behind pushes it; it answers one from the front
void CSumo::HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage) {
    m_comeOnPeriod.Restart();
    int mode = ModeNumber(this);
    if (mode == 8) {
        if (PlayerIsBehind()) SelectKnockoutAnim(m_knockouts);
    } else if (!IsKnockoutMode(ModeNumber(this)) && attack != 8) {
        if (PlayerIsBehind()) {
            if (m_isInRing) {
                if (mode == 22) m_summonPeriod.Restart();
                if (!IsSummoning()) {
                    m_nudgeScale = m_nudgeInRing;
                    m_canBePushedOut = 1;
                    SetModeLocked(this, 0);
                    SetMode(19);
                }
            } else {
                SetModeLocked(this, 0);
                SetMode(8);
            }
        } else {
            DoBellyBounce();
        }
    }
    CCreature::HandleAttackFromPlayer(player, attack, damage);
}

// 0x801B1644 (648 bytes): the start of the round, and who enters and leaves the ring
void CSumo::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    static const char* ENTERED = "Entered";
    static const char* EXITED = "Exited";
    if (message) {
        CCreature* player = Player(this);
        if (x_strcmp__FPCcT0(message, SUMO_SCORE) == 0) {
            if (!m_isFighting && !HasSumoWon()) {
                m_isFighting = 1;
                m_playerIsInRing = 1;
                m_tauntsBeforeApproach = 1;
                m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(player);
                SetGravityEffect(1.0f);
                SetMode(13);
                m_alsoIgnores &= ~8;
            }
        } else if (other == this) {
            if (x_strcmp__FPCcT0(message, ENTERED) == 0) {
                m_isInRing = 1;
            } else if (x_strcmp__FPCcT0(message, EXITED) == 0) {
                m_isInRing = 0;
                if (m_canBePushedOut && ModeNumber(this) != 8 && !IsKnockoutMode(ModeNumber(this))) {
                    SetModeLocked(this, 0);
                    SetMode(8);
                }
            }
        } else if (other == player) {
            if (x_strcmp__FPCcT0(message, ENTERED) == 0) {
                if (!m_playerHasEntered) {
                    SetHistory(kSumoRingEntered, 1);
                    m_playerHasEntered = 1;
                }
                m_playerIsInRing = 1;
            } else if (x_strcmp__FPCcT0(message, EXITED) == 0) {
                m_playerIsInRing = 0;
            }
        }
    }
    CActor::HandleHey(caller, other, message, range);
}

// 0x801B18CC (380 bytes): bounces the player away with its belly
int CSumo::DoBellyBounce() {
    if (ModeNumber(this) != 24 && m_canBellyBounce && ModeNumber(this) != 22 && !IsSummoning() && m_playerAngle.Angle() < 1.0471976f) {
        static float nearSquared = Square(4.0f);
        if (FlatDistanceSquared(this, Player(this)) < nearSquared) {
            if (!IsCloseToEdgeAndFacingAwayFromCenter(-2.0f)) {
                SetModeLocked(this, 0);
                return SetMode(24);
            }
        }
    }
    return 0;
}

// 0x801B1A48 (464 bytes)
int CSumo::IsCloseToEdgeAndFacingAwayFromCenter(float margin) const {
    static float minimumCosine = x_cos__Ff(1.4835298f);
    vector3 toCenter = m_ring->m_position;
    toCenter -= Position();
    vector3 forward = ForwardInWorld();
    NormalizeFlat(toCenter);
    NormalizeFlat(forward);
    if (Dot(toCenter, forward) > minimumCosine) return 0;
    if (SignedDistanceToBoundary__7CRegionCFRC7vector3(Ring(), Position()) < margin) return 0;
    return 1;
}

// 0x801B1C18 (248 bytes)
void CSumo::EndRound(int sumoWins, int isLastRound) {
    unsigned short winner = kSumoRoundsWon;
    if (sumoWins) winner = kSumoRoundsLost;
    CountInHistory(winner);
    if (!isLastRound) CountInHistory(kSumoRounds);
}

// 0x801B1D10 (456 bytes)
void CSumo::AdvanceApproachMode(float) {
    SetTargets(Player(this));
    if (m_comeOnPeriod.m_elapsed > 3.0f || (m_escapeChance > 0 && x_rand2__Fii(0, 99) <= m_escapeChance)) {
        const float margin = -3.5f;
        if (SignedDistanceToBoundary__7CRegionCFRC7vector3(Ring(), m_position) > margin) {
            float angle = m_playerAngle.Angle();
            if (angle > 1.5707964f && angle < 4.712389f) {
                m_tauntsBeforeApproach = 1;
                SetMode(13);
                return;
            }
        }
    }
    if (DoBellyBounce()) return;
    if (m_summonPeriod.IsOver()) {
        SetMode(22);
    } else if (m_dashPeriod.IsOver()) {
        SetMode(13);
    } else if (m_comeOnPeriod.IsOver()) {
        if (m_playerAngle.Angle() < 0.5235988f) SetMode(20);
    }
}

inline int PlayerIsOutside(const CSumo* sumo) {
    int isOutside = 0;
    if (sumo->m_ring() && SignedDistanceToBoundary__7CRegionCFRC7vector3(sumo->Ring(), Player(sumo)->m_position) > 1.0f) isOutside = 1;
    return isOutside;
}

// 0x801B1ED8 (360 bytes)
void CSumo::AdvancePatrolMode(float) {
    int previousMode = 0;
    if (m_mode.Get()) previousMode = m_mode->m_previous;
    if (previousMode == 25) return;
    const float margin = -2.0f;
    int playerCannotFight = IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(Player(this));
    if (!playerCannotFight && !PlayerIsOutside(this) && !IsCloseToEdgeAndFacingAwayFromCenter(margin)) {
        SetMode(4);
    } else if (HasReachedMoveTarget(lbl_802831A4)) {
        PickNewPatrolTarget(0);
    } else if (m_summonPeriod.IsOver() && playerCannotFight) {
        SetMode(22);
    }
}

// 0x801B2040 (416 bytes): runs through the player
void CSumo::EnterAttackMode() {
    UseStep__6CActorFi(this, 0);
    m_movementScale = m_roundDashSpeed;
    SetModeLocked(this, 1);
    m_canBePushedOut = 1;
    const float distance = 10000.0f;
    m_dashTarget = Player(this)->m_position;
    m_dashTarget -= Position();
    m_dashTarget.y = 0.0f;
    NormalizeAll(m_dashTarget);
    m_dashTarget *= distance;
    m_dashTarget += Position();
    AimAt(this, m_dashTarget);
}

// The original linker removed the separate copy of this function.
inline int CSumo::DoDashAttack() {
    if (!IsCloseToEdgeAndFacingAwayFromCenter(-3.0f)) return SetMode(21);
    return 0;
}

// 0x801B21E0 (252 bytes)
void CSumo::AdvanceTauntMode(float) {
    if (!m_animationHasEnded) return;
    SetModeLocked(this, 0);
    if (m_tauntsBeforeApproach) {
        m_tauntsBeforeApproach = 0;
        SetMode(4);
    } else if (m_hasHitPlayer) {
        m_hasHitPlayer = 0;
        SetMode(4);
    } else if (!DoDashAttack()) {
        SetMode(2);
    }
}

// 0x801B22DC (664 bytes): loses its balance outside of the ring
void CSumo::EnterStunnedMode() {
    Clear(unknown1168);
    StartCountdown(m_times.m_stunned.Pick());
    ResetTargets();
    SetModeLocked(this, 1);
    vector3 goal = Position();
    goal -= PositionOf(m_ring.operator->());
    goal.y = 0.0f;
    const float distance = 10000.0f;
    NormalizeAll(goal);
    goal *= distance;
    const float turnRate = 10.0f;
    goal += PositionOf(m_ring.operator->());
    m_turnTarget.Set(goal);
    m_speedMultiplier = turnRate;
    Clear(EditVelocity(this));
    Clear(unknown1168);
    Clear(unknown1180);
    SetGravityEffect(0.0f);
}

// By the number of rounds that the sumo lost
static const char* PLAYER_KNOCKOUTS[] = {"player_knockout1", "player_knockout2", "player_knockout3"};
static const char* SUMO_KNOCKOUTS[] = {"sumo_knockout1", "sumo_knockout2", "sumo_knockout3"};

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses6CSumo1 = {m_ModeTable__Q26Bosses6CSumo1, &m_ModeHierarchy__Q26Bosses5CSumo};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses6CSumo1[] = {
    {26, "Pickup", CSumo1::EnterPickup, CSumo1::AdvancePickup, CSumo1::ExitPickup, 0, 0, 0},
    {27, "Punch", CSumo1::EnterPunch, CSumo1::AdvancePunch, CSumo1::ExitPunch, 0, 0, 0},
    {28, "Toss", CSumo1::EnterToss, CSumo1::AdvanceToss, CSumo1::ExitToss, 0, 0, 0},
    {29, "Knockout", CSumo1::EnterKnockout, CSumo1::AdvanceKnockout, CSumo1::ExitKnockout, 0, 0, 0},
    {30, "Knockout2", CSumo1::EnterKnockout2, CSumo1::AdvanceKnockout2, CSumo1::ExitKnockout2, 0, 0, 0},
    {31, "SummonPlayer", CSumo1::EnterSummonPlayer, CSumo1::AdvanceSummonPlayer, CSumo1::ExitSummonPlayer, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__Q26Bosses6CSumo1[] = {
    {"msat", 13, 1640, 0},
    {"bht", 13, 1648, 0},
    {"sf", 13, 1652, 0},
    {0, 0, 0, 0},
};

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

// 0x801B2574 (200 bytes): finds its actors
// Name INFERRED (not recovered): describes what the code does.
void CSumo1::Begin() {
    static const char* INTERFACE = "sumo interface history controller";
    static const char* RING_COLLISION = "sumo_collision";
    CCreature::Begin();
    for (LevelActors actor(FirstActor(m_level)); actor.HasMore(); ++actor) {
        if (x_strcmp__FPCcT0((*actor)->m_name, INTERFACE) == 0)
            m_interface.Link(*actor);
        else if (x_strcmp__FPCcT0((*actor)->m_name, RING_COLLISION) == 0)
            m_ringCollision.Link(*actor);
    }
}

// 0x801B263C (204 bytes)
void CSumo1::EnterModeAfterCollisionWithPlayer(CActor&) {
    if (ModeNumber(this) == 26 || ModeNumber(this) == 27 || ModeNumber(this) == 28) return;
    if (ModeNumber(this) == 24) {
        if (m_playerAngle.Angle() < 1.0471976f) m_hasHitPlayer = 1;
    } else {
        DoBellyBounce();
    }
}

inline float WithSign(float value, float sign) { return sign < 0.0f ? -value : value; }

// 0x801B2708 (1404 bytes)
void CSumo1::HandleHey(CActor& caller, CActor* other, const char* message, float range) {
    static const char* PUNCHED_PLAYER = "PunchedPlayer";
    static const char* RELEASE_PLAYER = "ReleasePlayer";
    static const char* SUMO_SCORED = "SumoScore";
    static const char* GIVE_THROW_VELOCITY = "GivePlayerThrowVelocity";
    static const char* THROW_PLAYER = "ThrowPlayer";
    static const char* RESTORE_USER_CONTROL = "RestoreUserControl";
    static const char* REMOVE_USER_CONTROL = "RemoveUserControl";
    if (message) {
        CCreature* player = Player(this);
        if (x_strcmp__FPCcT0(message, PUNCHED_PLAYER) == 0) {
            player->SetMode(0);
            player->SetMode(155);
        } else if (x_strcmp__FPCcT0(message, RELEASE_PLAYER) == 0) {
            CCreature* held = Player(this);
            AllowActions(held, kAllActions);
            held->HandleMessage(this, 9, 0, 0);
            HandleCause(6, this, GIVE_THROW_VELOCITY);
            float speed = Velocity(held).x;
            float up = Velocity(held).y;
            ChangeAngles(held).x = 0.0f;
            ChangeAngles(held).z = 0.0f;
            ChangeAngles(held).y = m_rotation.Angles().y;
            EditVelocity(held).x = WithSign(speed, BackwardInWorld().x);
            EditVelocity(held).z = WithSign(speed, BackwardInWorld().z);
            EditVelocity(held).y = up;
            HandleKnocked__13CPlayerObjectFv(held);
            HandleCause(6, this, THROW_PLAYER);
        } else if (x_strcmp__FPCcT0(message, SUMO_SCORE) == 0) {
            m_ringCollision->m_collidesWith |= 8;
            HandleCause(6, this, RESTORE_USER_CONTROL);
        } else if (m_isFighting && x_strcmp__FPCcT0(message, SUMO_SCORED) == 0) {
            HandleCause(6, this, REMOVE_USER_CONTROL);
            m_alsoIgnores |= 8;
            if (!m_roundIsLost && !IsKnockoutMode(ModeId())) {
                if (m_interface.IsSet()) m_interface->HandleCause(6, m_interface(), PLAYER_KNOCKOUTS[m_roundsWon]);
                if (!IsDead(player)) {
                    m_roundIsLost = 1;
                    SetModeLocked(this, 0);
                    SetMode(25);
                    if (HasSumoWon()) player->RemovePublicSetting(static_cast<PublicSettingType>(0x2000));
                }
            }
        }
    }
    CSumo::HandleHey(caller, other, message, range);
}

static const char* PLAYER_BROKE_FREE_CAUSE_NAME = "PlayerBrokeFree";

// 0x801B2C84 (112 bytes)
int CSumo1::IsSummoning() const {
    return ModeNumber(this) == 31 || ModeNumber(this) == 26 || ModeNumber(this) == 27 || ModeNumber(this) == 28;
}

// 0x801B2CF4 (360 bytes): pulls the player
void CSumo1::ApplySummonPlayerForce() const {
    const float forceRate = 0.525f;
    CCreature* player = Player(this);
    vector3 pull = player->m_position;
    pull -= Position();
    pull.y = 0.0f;
    NormalizeAll(pull);
    pull *= m_summonForce * (m_summonTime * forceRate);
    player->m_movement += pull;
}

// 0x801B2E5C (368 bytes)
void CSumo1::AdvanceSummonPlayerMode(float time) {
    CCreature* player = Player(this);
    if (m_summonDelay >= 0.0f) {
        if (m_summonDelay < 1.5f) {
            m_summonDelay += time;
            return;
        }
        AllowActions(player, kNoActions);
        m_summonDelay = -1.0f;
    }
    m_summonTime += time;
    if (IsPlayerInLedgeGrabMode__13CPlayerObjectCFv(player)) {
        player->SetMode(1);
        return;
    }
    ApplySummonPlayerForce();
    static float PICKUP_DIST_SQRD = Square(3.0f);
    if (FlatDistanceSquared(this, player) < PICKUP_DIST_SQRD)
        SetMode(26);
    else if (m_summonTime > m_maximumSummonTime)
        SetMode(4);
}

static const char* SCREEN_FADE1_CAUSE_NAME = "StartScreenFade1";
static const char* END_ROUND1_CAUSE_NAME = "EndRound1";
static const char* SCREEN_FADE2_CAUSE_NAME = "StartScreenFade2";
static const char* END_ROUND2_CAUSE_NAME = "EndRound2";

extern "C" const CActorModeInfoList m_ModeHierarchy__Q26Bosses6CSumo2 = {m_ModeTable__Q26Bosses6CSumo2, &m_ModeHierarchy__Q26Bosses5CSumo};

extern "C" const CActorModeInfo m_ModeTable__Q26Bosses6CSumo2[] = {
    {26, "EdgeGrab", CSumo2::EnterEdgeGrab, CSumo2::AdvanceEdgeGrab, CSumo2::ExitEdgeGrab, 0, 0, 0},
    {27, "SummonRock", CSumo2::EnterSummonRock, CSumo2::AdvanceSummonRock, CSumo2::ExitSummonRock, 0, 0, 0},
    {28, "ThrowRock", CSumo2::EnterThrowRock, CSumo2::AdvanceThrowRock, CSumo2::ExitThrowRock, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
};

extern "C" const CProperty MemberProperties__Q26Bosses6CSumo2[] = {
    {"sak3", 13, 1616, 0},
    {"tsak3", 13, 1620, &lbl_80281F48},
    {"dasatk", 13, 1624, 0},
    {0, 0, 0, 0},
};

// 0x801B2FCC (248 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CSumo2::Update(float time) {
    if (IsDead(Player(this)) && Mode(this) != 1 && Mode(this) != 25) {
        SetModeLocked(this, 0);
        SetMode(25);
    }
    CSumo::Update(time);
}

// It gets faster with each round that the player wins.
inline void CSumo::AssignRoundAttributes() {
    switch (History(kSumoRoundsWon)) {
    case 0:
        m_roundMovingSpeed = m_movingSpeeds[0];
        m_roundTurningSpeed = m_turningSpeeds[0];
        m_roundDashSpeed = m_dashSpeeds[0];
        m_escapeChance = 0;
        break;
    case 1:
        m_roundMovingSpeed = m_movingSpeeds[1];
        m_roundTurningSpeed = m_turningSpeeds[1];
        m_roundDashSpeed = m_dashSpeeds[1];
        m_escapeChance = 5;
        break;
    case 2:
        m_roundMovingSpeed = m_movingSpeeds[2];
        m_roundTurningSpeed = m_turningSpeeds[2];
        m_roundDashSpeed = m_dashSpeeds[2];
        m_escapeChance = 99;
        break;
    }
}

// 0x801B30C4 (320 bytes)
void CSumo2::AssignMovementAttributes() {
    int roundsWon = History(kSumoRoundsWon);
    if (roundsWon <= 2) {
        AssignRoundAttributes();
        switch (roundsWon) {
        case 0:
            m_escapeChance = 49;
            break;
        case 1:
            m_escapeChance = 99;
            break;
        }
    } else {
        m_roundMovingSpeed = m_lastMovingSpeed;
        m_roundTurningSpeed = m_lastTurningSpeed;
        m_roundDashSpeed = m_lastDashSpeed;
        m_escapeChance = 99;
    }
}

// String of the inline functions that wait for a resource; not used in this build.
extern "C" const char lbl_80281E5C[] = "Blocking on an async load for CRC=%x.\n";

// 0x801B3204 (100 bytes): the compiler made it in the original, for CSumo1::m_pSumo and a static variable of a header
extern "C" void fn_801B3204(int initialize, unsigned int priority) {
    if (priority != 0xFFFF) return;
    if (initialize) {
        staticObject.m_value = 0;
        CSumo1::m_pSumo.m_links[1] = 0;
        CSumo1::m_pSumo.m_links[0] = 0;
        CSumo1::m_pSumo.m_target = 0;
    } else {
        if (!CSumo1::m_pSumo.m_target) return;
        ActorRef* next = static_cast<ActorRef*>(CSumo1::m_pSumo.m_links[0]);
        ActorRef* previous = static_cast<ActorRef*>(CSumo1::m_pSumo.m_links[1]);
        next->m_links[1] = previous;
        previous->m_links[0] = next;
    }
}

// The constants of PlayerIsBehind. The original linker removed its separate copy, but not these.
extern "C" const float lbl_80281E84[] = {0.0f, 2.0943952f, 4.1887903f};

// 0x801B3268 (32 bytes)
void CSumo::EnterFlinch(CActor& actor) {
    static_cast<CSumo&>(actor).EnterFlinchMode();
}

// 0x801B3288 (32 bytes)
void CSumo::AdvanceFlinch(CActor& actor, float time) {
    static_cast<CSumo&>(actor).AdvanceFlinchMode(time);
}

// 0x801B32A8 (32 bytes)
void CSumo::ExitFlinch(CActor& actor) {
    static_cast<CSumo&>(actor).ExitFlinchMode();
}

// 0x801B32C8 (32 bytes)
void CSumo::EnterLaugh(CActor& actor) {
    static_cast<CSumo&>(actor).EnterLaughMode();
}

// 0x801B32E8 (32 bytes)
void CSumo::AdvanceLaugh(CActor& actor, float time) {
    static_cast<CSumo&>(actor).AdvanceLaughMode(time);
}

// 0x801B3308 (32 bytes)
void CSumo::ExitLaugh(CActor& actor) {
    static_cast<CSumo&>(actor).ExitLaughMode();
}

// 0x801B3328 (32 bytes)
void CSumo::EnterComeOn(CActor& actor) {
    static_cast<CSumo&>(actor).EnterComeOnMode();
}

// 0x801B3348 (32 bytes)
void CSumo::AdvanceComeOn(CActor& actor, float time) {
    static_cast<CSumo&>(actor).AdvanceComeOnMode(time);
}

// 0x801B3368 (32 bytes)
void CSumo::ExitComeOn(CActor& actor) {
    static_cast<CSumo&>(actor).ExitComeOnMode();
}

// 0x801B3388 (32 bytes)
void CSumo::EnterPreAttack(CActor& actor) {
    static_cast<CSumo&>(actor).EnterPreAttackMode();
}

// 0x801B33A8 (32 bytes)
void CSumo::AdvancePreAttack(CActor& actor, float time) {
    static_cast<CSumo&>(actor).AdvancePreAttackMode(time);
}

// 0x801B33C8 (32 bytes)
void CSumo::ExitPreAttack(CActor& actor) {
    static_cast<CSumo&>(actor).ExitPreAttackMode();
}

// 0x801B33E8 (32 bytes)
void CSumo::EnterPresummon(CActor& actor) {
    static_cast<CSumo&>(actor).EnterPresummonMode();
}

// 0x801B3408 (32 bytes)
void CSumo::AdvancePresummon(CActor& actor, float time) {
    static_cast<CSumo&>(actor).AdvancePresummonMode(time);
}

// 0x801B3428 (32 bytes)
void CSumo::ExitPresummon(CActor& actor) {
    static_cast<CSumo&>(actor).ExitPresummonMode();
}

// 0x801B3448 (32 bytes)
void CSumo::EnterKnockout3(CActor& actor) {
    static_cast<CSumo&>(actor).EnterKnockout3Mode();
}

// 0x801B3468 (32 bytes)
void CSumo::AdvanceKnockout3(CActor& actor, float time) {
    static_cast<CSumo&>(actor).AdvanceKnockout3Mode(time);
}

// 0x801B3488 (32 bytes)
void CSumo::ExitKnockout3(CActor& actor) {
    static_cast<CSumo&>(actor).ExitKnockout3Mode();
}

// 0x801B34A8 (32 bytes)
void CSumo::EnterBellyBounce(CActor& actor) {
    static_cast<CSumo&>(actor).EnterBellyBounceMode();
}

// 0x801B34C8 (32 bytes)
void CSumo::AdvanceBellyBounce(CActor& actor, float time) {
    static_cast<CSumo&>(actor).AdvanceBellyBounceMode(time);
}

// 0x801B34E8 (32 bytes)
void CSumo::ExitBellyBounce(CActor& actor) {
    static_cast<CSumo&>(actor).ExitBellyBounceMode();
}

// 0x801B3508 (92 bytes): the destructor
extern "C" void __dt__Q26Bosses5CSumoFv(CSumo* self, int flags) {
    SetMethodTable(self, __vt__Q26Bosses5CSumo);
    destroyPointer(&self->m_playerAngle.m_actor, 2);
    destroyPointer(&self->m_ring, 2);
    __dt__13CBossCreatureFv(self, flags);
}

// 0x801B3564 (124 bytes)
void CSumo::Setup() {
    m_roundsWon = 0;
    m_knockouts = 0;
    InitializeData();
    CCreature::Setup();
    m_collidesWithPlayer = 0;
    m_speedMultiplier = 1.0f;
    UseStep__6CActorFi(this, 0);
    AddPublicSetting(static_cast<PublicSettingType>(32));
}

// 0x801B35E0 (100 bytes)
void CSumo::Reset() {
    InitializeData();
    CActor::Reset();
    SetMode(1);
}

// 0x801B3644 (8 bytes)
int CSumo::ShouldIgnoreObstacleHandling() const {
    return 1;
}

// 0x801B364C (48 bytes): nothing hurts it
// Name INFERRED (not recovered): describes what the code does.
void CSumo::HandleDamage(CDamageInfo& damage, int option) {
    damage.m_amount = 0.0f;
    CCreature::HandleDamage(damage, option);
}

// 0x801B367C (4 bytes)
void CSumo::HandleBeingHurt() {}

// 0x801B3680 (32 bytes)
void CSumo::HandleDeath() {
    CActor::HandleDeath();
}

// 0x801B36A0 (132 bytes)
void CSumo::EnterModeAfterCollisionWithPlayer(CActor&) {
    if (ModeId() == 24) {
        if (m_playerAngle.Angle() < 1.0471976f) m_hasHitPlayer = 1;
    } else {
        DoBellyBounce();
    }
}

// 0x801B3724 (4 bytes)
void CSumo::DetectAndTargetPlayer() {}

// 0x801B3728 (80 bytes)
int CSumo::EnterIdleOrNextBestMode() {
    if (!m_isFighting) return SetMode(1);
    return 0;
}

// 0x801B3778 (8 bytes)
int CSumo::DoIdle() {
    return 0;
}

// 0x801B3780 (8 bytes)
float CSumo::TurningSpeed() const {
    return m_roundTurningSpeed;
}

// 0x801B3788 (48 bytes)
float CSumo::MovingSpeed() const {
    if (ModeId() == 5) return 1.0f;
    return m_roundMovingSpeed;
}

// 0x801B37B8 (128 bytes): goes back first when it is too near to the edge for the attack
int CSumo::SetMode(int mode) {
    if (mode == 22 && ModeId() != 15) {
        const float margin = -1.2f;
        if (SignedDistanceToBoundary__7CRegionCFRC7vector3(Ring(), m_position) > margin) mode = 15;
    }
    return CCreature::SetMode(mode);
}

inline int CSumo::ParseSumoProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q26Bosses5CSumo) != 0)
        parsed = 1;
    else if (CCreature::ParseProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801B3838 (104 bytes)
int CSumo::ParseProperty(CTextFileParser& parser) {
    return ParseSumoProperty(parser);
}

// 0x801B38A0 (12 bytes)
const CActorModeInfo* CSumo::ModeTable() const {
    return m_ModeTable__Q26Bosses5CSumo;
}

// 0x801B38AC (12 bytes)
const CActorModeInfoList* CSumo::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses5CSumo;
}

extern "C" const float lbl_80281EA8 = -3.0f;  // of DoDashAttack

// 0x801B38B8 (116 bytes)
void CSumo::CommonKnockoutSetup() {
    ResetTargets();
    SetCollides(0);
    m_nudgeScale = 0.0f;
    m_nudgeScaleRate = 0.0f;
    m_knockouts++;
    m_alsoIgnores |= 8;
    Player(this)->RemovePublicSetting(static_cast<PublicSettingType>(0x2000));
}

// 0x801B392C (200 bytes)
void CSumo::AssignMovementAttributes() {
    AssignRoundAttributes();
}

// 0x801B39F4 (92 bytes)
int CSumo::IsAbleToLeaveStunModeToEnter(int mode) const {
    return mode == 25 || IsKnockoutMode(mode);
}

// 0x801B3A50 (124 bytes)
int CSumo::IgnorePlayerOutsideOfRing() const {
    return PlayerIsOutside(this);
}

// 0x801B3ACC (64 bytes)
void CSumo::EnterApproachMode() {
    SetTargets(Player(this));
}

// 0x801B3B0C (4 bytes)
void CSumo::ExitApproachMode() {}

// 0x801B3B10 (92 bytes): goes to the middle of the ring
void CSumo::EnterReturnMode() {
    m_moveTarget.Set(m_ring()->m_position);
    m_turnTarget.Set(m_ring()->m_position);
}

// 0x801B3B6C (104 bytes)
void CSumo::AdvanceReturnMode(float) {
    const float returnTime = 0.75f;
    if (ModeTime() > returnTime) SetMode(22);
}

// 0x801B3BD4 (4 bytes)
void CSumo::ExitReturnMode() {}

// 0x801B3BD8 (56 bytes)
void CSumo::EnterPatrolMode() {
    PickNewPatrolTarget(0);
}

// 0x801B3C10 (124 bytes)
void CSumo::EnterPreAttackMode() {
    SetModeLocked(this, 1);
    ResetTargets();
    m_speedMultiplier = 5.0f;
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
}

// 0x801B3C8C (108 bytes)
void CSumo::AdvancePreAttackMode(float) {
    if (m_animationHasEnded) {
        SetModeLocked(this, 0);
        SetMode(5);
    }
}

// 0x801B3CF8 (16 bytes)
void CSumo::ExitPreAttackMode() {
    m_speedMultiplier = 1.0f;
}

// 0x801B3D08 (68 bytes)
void CSumo::AdvanceAttackMode(float) {
    AimAt(this, m_dashTarget);
}

// 0x801B3D4C (136 bytes)
void CSumo::ExitAttackMode() {
    UseStep__6CActorFi(this, 1);
    m_movementScale = 1.0f;
    m_dashPeriod.Restart();
}

// 0x801B3DD4 (200 bytes)
void CSumo::EnterPresummonMode() {
    SetModeLocked(this, 1);
    ResetTargets();
    Clear(EditVelocity(this));
    m_savedMass = Mass(this);
    SetMass(this, 0.0f);
}

// 0x801B3E9C (104 bytes)
void CSumo::AdvancePresummonMode(float) {
    if (m_animationHasEnded) {
        SetModeLocked(this, 0);
        DoSummonAttack();
    }
}

// 0x801B3F04 (80 bytes)
void CSumo::ExitPresummonMode() {
    SetMass(this, m_savedMass);
}

// 0x801B3F54 (180 bytes)
void CSumo::EnterTauntMode() {
    m_speedMultiplier = 5.0f;
    SetModeLocked(this, 1);
    m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    if (!m_tauntsBeforeApproach) {
        if (!m_hasHitPlayer) {
            m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
        } else {
            m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
            m_enemy.Set__Q210CGeneralAi7CTargetFP6CActor(0);
        }
    }
}

inline void EndTaunt(CSumo* sumo) { sumo->m_speedMultiplier = 1.0f; }

// 0x801B4008 (16 bytes)
void CSumo::ExitTauntMode() {
    EndTaunt(this);
}

// 0x801B4018 (120 bytes)
void CSumo::AdvanceStunnedMode(float) {
    UseStep__6CActorFi(this, 0);
    if (m_countdown.m_hasExpired) {
        m_tauntsBeforeApproach = 1;
        m_turnTarget.Set(m_ring->m_position);
        SetMode(13);
    }
}

// 0x801B4090 (60 bytes)
void CSumo::ExitStunnedMode() {
    m_canBePushedOut = 0;
    m_speedMultiplier = 1.0f;
    SetGravityEffect(1.0f);
}

// 0x801B40CC (32 bytes)
void CSumo::EnterFlinchMode() {
    ResetTargets();
}

// 0x801B40EC (72 bytes)
void CSumo::AdvanceFlinchMode(float) {
    if (m_animationHasEnded) SetMode(4);
}

// 0x801B4134 (4 bytes)
void CSumo::ExitFlinchMode() {}

// 0x801B4138 (108 bytes)
void CSumo::EnterLaughMode() {
    ResetTargets();
    m_roundsWon++;
    SetModeLocked(this, 1);
    SetGravityEffect(0.0f);
}

// 0x801B41A4 (156 bytes)
void CSumo::AdvanceLaughMode(float) {
    if (m_animationHasEnded) {
        EndRound(1, HasSumoWon());
        SetModeLocked(this, 0);
        SetMode(1);
    }
}

// 0x801B4240 (4 bytes)
void CSumo::ExitLaughMode() {}

// 0x801B4244 (32 bytes)
void CSumo::EnterComeOnMode() {
    ResetTargets();
}

// 0x801B4264 (72 bytes)
void CSumo::AdvanceComeOnMode(float) {
    if (m_animationHasEnded) SetMode(4);
}

// 0x801B42AC (116 bytes)
void CSumo::ExitComeOnMode() {
    m_comeOnPeriod.Restart();
}

// 0x801B4320 (136 bytes)
void CSumo::EnterBellyBounceMode() {
    ResetTargets();
    if (ModeId() == 5) m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
    SetModeLocked(this, 1);
}

// 0x801B43A8 (124 bytes)
void CSumo::AdvanceBellyBounceMode(float) {
    if (m_animationHasEnded) {
        SetModeLocked(this, 0);
        int mode = 4;
        if (m_hasHitPlayer) mode = 13;
        SetMode(mode);
    }
}

// 0x801B4424 (4 bytes)
void CSumo::ExitBellyBounceMode() {}

// 0x801B4428 (76 bytes)
void CSumo::EnterKnockout3Mode() {
    CommonKnockoutSetup();
    AddPublicSetting(static_cast<PublicSettingType>(0x80000));
}

// 0x801B4474 (84 bytes)
void CSumo::AdvanceKnockout3Mode(float) {
    Clear(EditVelocity(this));
}

// 0x801B44C8 (36 bytes)
void CSumo::ExitKnockout3Mode() {
    SetCollides(1);
}

// 0x801B44EC (32 bytes)
void CSumo1::EnterPickup(CActor& actor) {
    static_cast<CSumo1&>(actor).EnterPickupMode();
}

// 0x801B450C (32 bytes)
void CSumo1::AdvancePickup(CActor& actor, float time) {
    static_cast<CSumo1&>(actor).AdvancePickupMode(time);
}

// 0x801B452C (32 bytes)
void CSumo1::ExitPickup(CActor& actor) {
    static_cast<CSumo1&>(actor).ExitPickupMode();
}

// 0x801B454C (32 bytes)
void CSumo1::EnterToss(CActor& actor) {
    static_cast<CSumo1&>(actor).EnterTossMode();
}

// 0x801B456C (32 bytes)
void CSumo1::AdvanceToss(CActor& actor, float time) {
    static_cast<CSumo1&>(actor).AdvanceTossMode(time);
}

// 0x801B458C (32 bytes)
void CSumo1::ExitToss(CActor& actor) {
    static_cast<CSumo1&>(actor).ExitTossMode();
}

// 0x801B45AC (32 bytes)
void CSumo1::EnterPunch(CActor& actor) {
    static_cast<CSumo1&>(actor).EnterPunchMode();
}

// 0x801B45CC (32 bytes)
void CSumo1::AdvancePunch(CActor& actor, float time) {
    static_cast<CSumo1&>(actor).AdvancePunchMode(time);
}

// 0x801B45EC (32 bytes)
void CSumo1::ExitPunch(CActor& actor) {
    static_cast<CSumo1&>(actor).ExitPunchMode();
}

// 0x801B460C (32 bytes)
void CSumo1::EnterKnockout(CActor& actor) {
    static_cast<CSumo1&>(actor).EnterKnockoutMode();
}

// 0x801B462C (32 bytes)
void CSumo1::AdvanceKnockout(CActor& actor, float time) {
    static_cast<CSumo1&>(actor).AdvanceKnockoutMode(time);
}

// 0x801B464C (32 bytes)
void CSumo1::ExitKnockout(CActor& actor) {
    static_cast<CSumo1&>(actor).ExitKnockoutMode();
}

// 0x801B466C (32 bytes)
void CSumo1::EnterKnockout2(CActor& actor) {
    static_cast<CSumo1&>(actor).EnterKnockout2Mode();
}

// 0x801B468C (32 bytes)
void CSumo1::AdvanceKnockout2(CActor& actor, float time) {
    static_cast<CSumo1&>(actor).AdvanceKnockout2Mode(time);
}

// 0x801B46AC (32 bytes)
void CSumo1::ExitKnockout2(CActor& actor) {
    static_cast<CSumo1&>(actor).ExitKnockout2Mode();
}

// 0x801B46CC (32 bytes)
void CSumo1::EnterSummonPlayer(CActor& actor) {
    static_cast<CSumo1&>(actor).EnterSummonPlayerMode();
}

// 0x801B46EC (32 bytes)
void CSumo1::AdvanceSummonPlayer(CActor& actor, float time) {
    static_cast<CSumo1&>(actor).AdvanceSummonPlayerMode(time);
}

// 0x801B470C (32 bytes)
void CSumo1::ExitSummonPlayer(CActor& actor) {
    static_cast<CSumo1&>(actor).ExitSummonPlayerMode();
}

// 0x801B472C (128 bytes): the destructor
extern "C" void __dt__Q26Bosses6CSumo1Fv(CSumo1* self, int flags) {
    SetMethodTable(self, __vt__Q26Bosses6CSumo1);
    destroyPointer(&self->m_ringCollision, 2);
    destroyPointer(&self->m_interface, 2);
    SetMethodTable(self, __vt__Q26Bosses5CSumo);
    destroyPointer(&self->m_playerAngle.m_actor, 2);
    destroyPointer(&self->m_ring, 2);
    __dt__13CBossCreatureFv(self, flags);
}

inline CSumo1::CSumo1(const char* name, const char* className, const char* geometryFileName)
    : CSumo(name, className, geometryFileName), m_maximumSummonTime(0.0f), m_maximumHoldTime(0.0f), m_summonForce(0.0f) {
    m_interface.Link(0);
}

extern "C" const float lbl_80281EE8 = 0.0f;  // of the constructor, whose separate copy the original linker removed

// 0x801B47AC (164 bytes)
CActor* CSumo1::Make(const char* name, const char* className, const char* geometryFileName) {
    m_pSumo.Link(new CSumo1(name, className, geometryFileName));
    return m_pSumo();
}

// 0x801B4850 (72 bytes)
void CSumo1::InitializeData() {
    CSumo::InitializeData();
    m_roundHasEnded = 0;
    m_holdTime = m_summonTime = m_summonDelay = 0.0f;
}

// 0x801B4898 (148 bytes)
int CSumo1::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q26Bosses6CSumo1) != 0)
        parsed = 1;
    else if (ParseSumoProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801B492C (12 bytes)
const CActorModeInfo* CSumo1::ModeTable() const {
    return m_ModeTable__Q26Bosses6CSumo1;
}

// 0x801B4938 (12 bytes)
const CActorModeInfoList* CSumo1::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses6CSumo1;
}

// 0x801B4944 (132 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CSumo1::Update(float time) {
    CSumo::Update(time);
    if (m_isFighting && !IsKnockoutMode(ModeId())) Player(this)->AddPublicSetting(static_cast<PublicSettingType>(0x2000));
}

// 0x801B49C8 (232 bytes)
int CSumo1::HandleMessage(CActor* from, int message, const void* first, const void* second) {
    if (message == 8) {
        AllowActions(Player(this), kAllActions);
        HandleCause(6, this, PLAYER_BROKE_FREE_CAUSE_NAME);
        TurnOnCollisionWithPlayer();
        m_canBellyBounce = 0;
        m_tauntsBeforeApproach = 0;
        m_hasHitPlayer = 0;
        SetModeLocked(this, 0);
        SetMode(13);
    } else {
        return CActor::HandleMessage(from, message, first, second);
    }
    return 0;
}

// 0x801B4AB0 (104 bytes)
void CSumo1::BouncePlayer() {
    Player(this)->RemovePublicSetting(static_cast<PublicSettingType>(0x2000));
    BounceAndDamage(*Player(this));
    Player(this)->AddPublicSetting(static_cast<PublicSettingType>(0x2000));
}

// 0x801B4B18 (32 bytes)
int CSumo1::IsKnockoutMode(int mode) const {
    return mode == 29 || mode == 30 || mode == 23;
}

// 0x801B4B38 (232 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CSumo1::CommonKnockoutSetup() {
    if (m_interface.IsSet()) m_interface->HandleCause(6, m_interface(), SUMO_KNOCKOUTS[m_knockouts]);
    ResetTargets();
    SetCollides(0);
    m_nudgeScale = 0.0f;
    m_nudgeScaleRate = 0.0f;
    m_knockouts++;
    m_alsoIgnores |= 8;
    Player(this)->RemovePublicSetting(static_cast<PublicSettingType>(0x2000));
}

// 0x801B4C20 (20 bytes)
int CSumo1::HasSumoWon() const {
    return m_roundsWon == 3;
}

// 0x801B4C34 (140 bytes)
void CSumo1::SelectKnockoutAnim(int number) {
    switch (number) {
    case 0:
        SetMode(29);
        break;
    case 1:
        SetMode(30);
        break;
    case 2:
        SetMode(23);
        break;
    }
}

// 0x801B4CC0 (68 bytes)
void CSumo1::DoSummonAttack() {
    m_summonTime = 0.0f;
    SetMode(31);
}

// 0x801B4D04 (24 bytes)
void CSumo1::ExitTauntMode() {
    m_canBellyBounce = 1;
    EndTaunt(this);
}

// 0x801B4D1C (180 bytes)
void CSumo1::EnterPickupMode() {
    ResetTargets();
    TurnOffCollisionWithPlayer(0.0f);
    SetModeLocked(this, 1);
    CCreature* player = Player(this);
    AllowActions(player, kNoActions);
    player->SetMode(154);
    fn_80195D54(player, this, 1);
}

// 0x801B4DD0 (108 bytes)
void CSumo1::AdvancePickupMode(float) {
    if (m_animationHasEnded) {
        SetModeLocked(this, 0);
        SetMode(27);
    }
}

// 0x801B4E3C (4 bytes)
void CSumo1::ExitPickupMode() {}

// 0x801B4E40 (148 bytes)
void CSumo1::EnterPunchMode() {
    m_speedMultiplier = 5.0f;
    m_turnTarget.Set(m_ring()->m_position);
    m_moveTarget.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    m_enemy.Set__Q210CGeneralAi7CTargetFP6CActor(0);
    m_holdTime = 0.0f;
    SetModeLocked(this, 1);
}

// 0x801B4ED4 (120 bytes)
void CSumo1::AdvancePunchMode(float time) {
    m_holdTime += time;
    if (m_holdTime > m_maximumHoldTime) {
        SetModeLocked(this, 0);
        SetMode(28);
    }
}

// 0x801B4F4C (16 bytes)
void CSumo1::ExitPunchMode() {
    m_speedMultiplier = 1.0f;
}

// 0x801B4F5C (80 bytes)
void CSumo1::EnterTossMode() {
    ResetTargets();
    SetModeLocked(this, 1);
}

// 0x801B4FAC (112 bytes)
void CSumo1::AdvanceTossMode(float) {
    if (m_animationHasEnded) {
        m_hasHitPlayer = 1;
        SetModeLocked(this, 0);
        SetMode(13);
    }
}

// 0x801B501C (52 bytes)
void CSumo1::ExitTossMode() {
    TurnOnCollisionWithPlayer();
}

// 0x801B5050 (172 bytes)
void CSumo1::EnterSummonPlayerMode() {
    m_summonDelay = 0.0f;
    ResetTargets();
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
    m_speedMultiplier = 5.0f;
    m_savedMass = Mass(this);
    SetMass(this, 0.0f);
}

// 0x801B50FC (188 bytes)
void CSumo1::ExitSummonPlayerMode() {
    m_summonPeriod.Restart();
    AllowActions(Player(this), kAllActions);
    m_speedMultiplier = 1.0f;
    SetMass(this, m_savedMass);
}

// 0x801B51B8 (124 bytes)
void CSumo1::EnterKnockoutMode() {
    m_ringCollision->m_collidesWith &= ~8;
    CommonKnockoutSetup();
    HandleCause(6, this, SCREEN_FADE1_CAUSE_NAME);
}

// 0x801B5234 (172 bytes)
void CSumo1::AdvanceKnockoutMode(float) {
    Clear(EditVelocity(this));
    if (m_animationHasEnded && !m_roundHasEnded) {
        EndRound(0, 0);
        m_roundHasEnded = 1;
        HandleCause(6, this, END_ROUND1_CAUSE_NAME);
    }
}

// 0x801B52E0 (36 bytes)
void CSumo1::ExitKnockoutMode() {
    SetCollides(1);
}

// 0x801B5304 (124 bytes)
void CSumo1::EnterKnockout2Mode() {
    m_ringCollision->m_collidesWith &= ~8;
    CommonKnockoutSetup();
    HandleCause(6, this, SCREEN_FADE2_CAUSE_NAME);
}

// 0x801B5380 (172 bytes)
void CSumo1::AdvanceKnockout2Mode(float) {
    Clear(EditVelocity(this));
    if (m_animationHasEnded && !m_roundHasEnded) {
        EndRound(0, 0);
        m_roundHasEnded = 1;
        HandleCause(6, this, END_ROUND2_CAUSE_NAME);
    }
}

// 0x801B542C (36 bytes)
void CSumo1::ExitKnockout2Mode() {
    SetCollides(1);
}

// 0x801B5450 (32 bytes)
void CSumo2::EnterEdgeGrab(CActor& actor) {
    static_cast<CSumo2&>(actor).EnterEdgeGrabMode();
}

// 0x801B5470 (32 bytes)
void CSumo2::AdvanceEdgeGrab(CActor& actor, float time) {
    static_cast<CSumo2&>(actor).AdvanceEdgeGrabMode(time);
}

// 0x801B5490 (32 bytes)
void CSumo2::ExitEdgeGrab(CActor& actor) {
    static_cast<CSumo2&>(actor).ExitEdgeGrabMode();
}

// 0x801B54B0 (32 bytes)
void CSumo2::EnterSummonRock(CActor& actor) {
    static_cast<CSumo2&>(actor).EnterSummonRockMode();
}

// 0x801B54D0 (32 bytes)
void CSumo2::AdvanceSummonRock(CActor& actor, float time) {
    static_cast<CSumo2&>(actor).AdvanceSummonRockMode(time);
}

// 0x801B54F0 (32 bytes)
void CSumo2::ExitSummonRock(CActor& actor) {
    static_cast<CSumo2&>(actor).ExitSummonRockMode();
}

// 0x801B5510 (32 bytes)
void CSumo2::EnterThrowRock(CActor& actor) {
    static_cast<CSumo2&>(actor).EnterThrowRockMode();
}

// 0x801B5530 (32 bytes)
void CSumo2::AdvanceThrowRock(CActor& actor, float time) {
    static_cast<CSumo2&>(actor).AdvanceThrowRockMode(time);
}

// 0x801B5550 (32 bytes)
void CSumo2::ExitThrowRock(CActor& actor) {
    static_cast<CSumo2&>(actor).ExitThrowRockMode();
}

// 0x801B5570 (92 bytes): the destructor
extern "C" void __dt__Q26Bosses6CSumo2Fv(CSumo2* self, int flags) {
    SetMethodTable(self, __vt__Q26Bosses5CSumo);
    destroyPointer(&self->m_playerAngle.m_actor, 2);
    destroyPointer(&self->m_ring, 2);
    __dt__13CBossCreatureFv(self, flags);
}

inline CSumo2::CSumo2(const char* name, const char* className, const char* geometryFileName)
    : CSumo(name, className, geometryFileName), m_lastMovingSpeed(0.0f), m_lastTurningSpeed(0.0f), m_lastDashSpeed(0.0f) {}

extern "C" const float lbl_80281F28 = 0.0f;  // of the constructor, whose separate copy the original linker removed

// 0x801B55CC (112 bytes)
CActor* CSumo2::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CSumo2(name, className, geometryFileName);
}

// 0x801B563C (56 bytes)
void CSumo2::InitializeData() {
    CSumo::InitializeData();
    m_rockCount = 0;
    m_rocksThrown = 0;
}

// 0x801B5674 (148 bytes)
int CSumo2::ParseProperty(CTextFileParser& parser) {
    int parsed = 0;
    if (parser.GetProperty(this, MemberProperties__Q26Bosses6CSumo2) != 0)
        parsed = 1;
    else if (ParseSumoProperty(parser) != 0)
        parsed = 1;
    return parsed;
}

// 0x801B5708 (12 bytes)
const CActorModeInfo* CSumo2::ModeTable() const {
    return m_ModeTable__Q26Bosses6CSumo2;
}

// 0x801B5714 (12 bytes)
const CActorModeInfoList* CSumo2::ModeHierarchy() const {
    return &m_ModeHierarchy__Q26Bosses6CSumo2;
}

// 0x801B5720 (64 bytes)
// Name INFERRED (not recovered): describes what the code does.
void CSumo2::BouncePlayer() {
    BounceAndDamage(*Player(this));
}

// 0x801B5760 (28 bytes)
int CSumo2::IsKnockoutMode(int mode) const {
    return mode == 26 || mode == 23;
}

// 0x801B577C (20 bytes)
int CSumo2::HasSumoWon() const {
    return m_roundsWon == 1;
}

// 0x801B5790 (120 bytes)
void CSumo2::SelectKnockoutAnim(int number) {
    switch (number) {
    case 0:
    case 1:
    case 2:
        SetMode(26);
        break;
    case 3:
        SetMode(23);
        break;
    }
}

// 0x801B5808 (124 bytes)
void CSumo2::DoSummonAttack() {
    m_rocksThrown = 0;
    m_rockCount = maxInt(x_rand2__Fii(-1, 1) + 3, 1);
    SetMode(27);
}

// 0x801B5884 (68 bytes)
int CSumo2::IsSummoning() const {
    return ModeNumber(this) == 27 || ModeNumber(this) == 28;
}

// 0x801B58C8 (52 bytes)
void CSumo2::EnterEdgeGrabMode() {
    CommonKnockoutSetup();
}

// 0x801B58FC (140 bytes)
void CSumo2::AdvanceEdgeGrabMode(float) {
    Clear(EditVelocity(this));
    if (m_animationHasEnded) {
        EndRound(0, 0);
        SetMode(0);
    }
}

// 0x801B5988 (36 bytes)
void CSumo2::ExitEdgeGrabMode() {
    SetCollides(1);
}

// 0x801B59AC (204 bytes)
void CSumo2::EnterSummonRockMode() {
    SetModeLocked(this, 1);
    ResetTargets();
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
    m_speedMultiplier = 5.0f;
    m_savedMass = Mass(this);
    SetMass(this, 0.0f);
}

// 0x801B5A78 (108 bytes)
void CSumo2::AdvanceSummonRockMode(float) {
    if (m_animationHasEnded) {
        SetModeLocked(this, 0);
        SetMode(28);
    }
}

// 0x801B5AE4 (92 bytes)
void CSumo2::ExitSummonRockMode() {
    m_speedMultiplier = 1.0f;
    SetMass(this, m_savedMass);
}

// 0x801B5B40 (192 bytes)
void CSumo2::EnterThrowRockMode() {
    SetModeLocked(this, 1);
    ResetTargets();
    m_turnTarget.Set__Q210CGeneralAi7CTargetFP6CActor(Player(this));
    m_savedMass = Mass(this);
    SetMass(this, 0.0f);
}

// 0x801B5C00 (136 bytes)
void CSumo2::AdvanceThrowRockMode(float) {
    if (m_animationHasEnded) {
        SetModeLocked(this, 0);
        int mode = 4;
        if (m_rocksThrown < m_rockCount) mode = 27;
        m_rocksThrown++;
        SetMode(mode);
    }
}

// 0x801B5C88 (168 bytes)
void CSumo2::ExitThrowRockMode() {
    if (m_rocksThrown >= m_rockCount) m_summonPeriod.Restart();
    SetMass(this, m_savedMass);
}

}

// 0x801B5D30 (44 bytes)
extern "C" void fn_801B5D30() {
    Bosses::fn_801B3204(1, 0xFFFF);
}

// 0x801B5D5C (44 bytes)
extern "C" void fn_801B5D5C() {
    Bosses::fn_801B3204(0, 0xFFFF);
}
