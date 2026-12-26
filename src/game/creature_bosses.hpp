#ifndef GAME_CREATURE_BOSSES_HPP
#define GAME_CREATURE_BOSSES_HPP

// The bosses Mummy, Sumo and Yabu with their forms. Class names: the symbols of the PS2 build. Fields: the constructors, the property
// tables and the functions that use them; the names are INFERRED. Each class declares its destructor first, as in creature_species.hpp.
#include "game/creature_species.hpp"

namespace x_std {
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair() : first(T1()), second(T2()) {}
    pair(const T1& a, const T2& b) : first(a), second(b) {}
};
}

// A period with a random variation. Reset picks the next length and clears the elapsed time.
class CRandomPeriod {
public:
    CRandomPeriod() : m_period(-1.0f), m_variation(-1.0f), m_length(-1.0f), m_elapsed(-1.0f) {}
    CRandomPeriod(float period, float variation)
        : m_period(period), m_variation(variation), m_length(-1.0f), m_elapsed(-1.0f) { Reset(); }
    void Reset() __asm__("fn_80254C58");
    // The same as Reset, expanded in place
    void Restart() {
        m_length = m_period + x_frand__Fff(-m_variation, m_variation);
        m_length = maxFloat(m_length, 0.0f);
        m_elapsed = 0.0f;
    }
    void Advance(float time) { m_elapsed += time; }
    bool IsOver() const { return m_elapsed > m_length; }

    float m_period;
    float m_variation;
    float m_length;
    float m_elapsed;
};

// The turning limits of the head
struct CHeadTurn {
    CHeadTurn(const vector3& low, const vector3& high)
        : m_low(low), m_high(high), unknown24(0.0f, 0.0f, 0.0f), unknown36(0.0f, 0.0f, 0.0f) {}

    vector3 m_low;
    vector3 m_high;
    vector3 unknown24;
    vector3 unknown36;
};

// One value for each health point that is left
template <int N>
struct CHealthTable {
    float At(int index) const { return m_values[index]; }
    float& operator[](int index) { return m_values[index]; }

    float m_values[N];
};

// The same, filled when it is made
extern "C" void fn_80226014(float* first, float* last, const float& value);  // x_std::fill
template <int N>
struct CFilledTable {
    CFilledTable(float value) { fn_80226014(m_values, m_values + N, value); }

    float m_values[N];
};

// A reference to an actor that is empty when it is made. INFERRED: the name
class CEmptyActorRef : public ActorRef {
public:
    CEmptyActorRef() __asm__("__t8safe_ptr1Z6CActor");
    bool IsSet() const { return m_target != 0; }
    int IsEmpty() const { return m_target == 0; }
};

// Counts the fireballs of a boss.
struct CFireballCounter {
    bool HasRoom() const { return m_count <= m_limit; }

    int unknown0;
    unsigned int m_limit;  // 4
    unsigned int m_count;  // 8
};

// Small functions that the bosses share. INFERRED: the names
extern "C" {
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const void*);
CActor* Region__6CActorCFi(const CActor*, int number);
}
inline int RegionCountOf(const CActor* actor) {
    return actor->m_associates.Get() ? size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(actor->m_associates->m_regions) : 0;
}
inline void Clear(vector3& v) { v.x = v.y = v.z = 0.0f; }
inline void SetModeLocked(CActor* actor, int isLocked) {
    bool hasMode = actor->m_mode.Get() != 0;
    if (hasMode) actor->m_mode->m_isLocked = isLocked;
}

namespace Bosses {

class CMummyBall;

// What the mummy and its ball share
class CBaseMummy : public CBossCreature {
public:
    CBaseMummy(const char* name, const char* className, const char* geometryFileName)
        : CBossCreature(name, className, geometryFileName), m_playerIsInArena(0), m_arena(0) {
        m_reportsFailedSteps = 0;
        m_hasFixedNudges = 1;
    }
    virtual ~CBaseMummy();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual void Setup();
    virtual void HandleBeingHurt();
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual void DetectAndTargetPlayer();

    // The bodies of Update, HandleHey and Setup. The compiler expanded them in the functions of the derived classes too.
    void UpdateInArena(float time);
    void NoticePlayer(CActor* other, const char* message);
    void SetupBase();

    int m_playerIsInArena;  // 1408: the region says "Entered" and "Exited"
    CRegion* m_arena;       // 1412: the region "ArenaBounds"
};

// Jumps on the player, and rolls up into a ball.
class CMummy : public CBaseMummy {
public:
    CMummy(const char* name, const char* className, const char* geometryFileName);
    virtual ~CMummy();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual void HandleDamage(CDamageInfo& damage, int option);
    virtual void HandleDeath();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void AdvanceIdleMode(float time);
    virtual void EnterStunnedMode();
    virtual void AdvanceStunnedMode(float time);
    void ExitStunnedMode();  // slot 179, fn_801CEBB8 in CCreature
    virtual void EnterRecoverMode();
    virtual void AdvanceRecoverMode(float time);
    virtual void EnterTauntMode();
    virtual void AdvanceTauntMode(float time);
    virtual void ExitTauntMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterRollUp(CActor& actor);
    static void AdvanceRollUp(CActor& actor, float time);
    static void ExitRollUp(CActor& actor);
    static void EnterUnroll(CActor& actor);
    static void AdvanceUnroll(CActor& actor, float time);
    static void ExitUnroll(CActor& actor);
    static void EnterSlamAttackJump(CActor& actor);
    static void AdvanceSlamAttackJump(CActor& actor, float time);
    static void ExitSlamAttackJump(CActor& actor);
    static void EnterSlamAttackLand(CActor& actor);
    static void AdvanceSlamAttackLand(CActor& actor, float time);
    static void ExitSlamAttackLand(CActor& actor);

    void EnterRollUpMode();
    void AdvanceRollUpMode(float time);
    void ExitRollUpMode();
    void EnterUnrollMode();
    void AdvanceUnrollMode(float time);
    void ExitUnrollMode();
    void EnterSlamAttackJumpMode();
    void AdvanceSlamAttackJumpMode(float time);
    void ExitSlamAttackJumpMode();
    void EnterSlamAttackLandMode();
    void AdvanceSlamAttackLandMode(float time);
    void ExitSlamAttackLandMode();

    CMummyBall* SpawnBall();  // INFERRED

    CMummyBall* m_ball;       // 1416
    int m_stunCountInRow;     // 1420
    float m_timeOverTarget;   // 1424: since it moved over the place where it lands; negative before that
    int m_startsFadeIn;       // 1428: the ball must appear now
    int m_ignoresNextHit;     // 1432: changes with each hit while it is stunned or recovers
};

// The mummy as a ball: rolls at the player and bounces.
class CMummyBall : public CBaseMummy {
public:
    CMummyBall(const char* name, const char* className, const char* geometryFileName);
    virtual ~CMummyBall();
    virtual void Update(float time);
    virtual const matrix4& RenderMatrix(matrix4& matrix) const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Begin();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void TurnOnCollisionWithPlayer();
    virtual void TurnOffCollisionWithPlayer(float time);
    virtual float MovingSpeed() const;
    virtual float TurningSpeed() const;
    virtual void EnterAttackMode();
    virtual void AdvanceAttackMode(float time);
    virtual void ExitAttackMode();
    virtual void AdvanceDieMode(float time);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterBounce(CActor& actor);
    static void AdvanceBounce(CActor& actor, float time);
    static void ExitBounce(CActor& actor);
    static void EnterLockedOn(CActor& actor);
    static void AdvanceLockedOn(CActor& actor, float time);
    static void ExitLockedOn(CActor& actor);

    void TransformBackIntoMummy();
    void EnterBounceMode();
    void AdvanceBounceMode(float time);
    void ExitBounceMode();
    void EnterLockedOnMode();
    void AdvanceLockedOnMode(float time);
    void ExitLockedOnMode();

    // The number of the last health point of the mummy, as an index of the values below
    int HealthLevel() const;

    CMummy* m_mummy;              // 1416
    CActor* m_shadow;             // 1420: shows where the ball lands
    float m_ballTime;             // 1424: how long it stays a ball; negative until it is picked
    float m_ballElapsed;          // 1428
    mutable float m_rollAngle;    // 1432
    int m_hasHitPlayer;           // 1436
    int m_keepsDirection;         // 1440: the next target is straight ahead
    int m_bounces;                // 1444
    CFilledTable<3> m_movingSpeeds;         // 1448: properties "is", "sah1", "sah2"
    CFilledTable<3> m_turningSpeeds;        // 1460: properties "its", "tsah1", "tsah2"
    CFilledTable<3> m_ballTimes;            // 1472: properties "ibat", "batfh", "batsh"
    CFilledTable<3> m_ballTimeVariations;   // 1484: properties "irat", "ratfh", "ratsh"
};

// What the two sumo wrestlers share. The player must push them out of the ring; they do the same to the player.
class CSumo : public CBossCreature {
public:
    CSumo(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSumo();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual void End();
    virtual void HandleDamage(CDamageInfo& damage, int option);
    virtual void HandleDeath();
    virtual void Reset();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int SetMode(int mode);
    virtual int EnterIdleOrNextBestMode();
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void HandleBeingHurt();
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual void DetectAndTargetPlayer();
    virtual float MovingSpeed() const;
    virtual float TurningSpeed() const;
    virtual int DoIdle();
    virtual int ShouldIgnoreObstacleHandling() const;
    virtual int IsAbleToLeaveStunModeToEnter(int mode) const;
    virtual void EnterPatrolMode();
    virtual void AdvancePatrolMode(float time);
    virtual void EnterApproachMode();
    virtual void AdvanceApproachMode(float time);
    virtual void ExitApproachMode();
    virtual void EnterAttackMode();
    virtual void AdvanceAttackMode(float time);
    virtual void ExitAttackMode();
    virtual void EnterStunnedMode();
    virtual void AdvanceStunnedMode(float time);
    void ExitStunnedMode();  // slot 179, fn_801CEBB8 in CCreature
    virtual void EnterTauntMode();
    virtual void AdvanceTauntMode(float time);
    virtual void ExitTauntMode();
    virtual void EnterReturnMode();
    virtual void AdvanceReturnMode(float time);
    virtual void ExitReturnMode();

    // The slots after those of CCreature
    virtual void InitializeData();                 // 212
    virtual int HasSumoWon() const = 0;            // 213: enough rounds
    virtual int IsKnockoutMode(int mode) const = 0;  // 214
    virtual void CommonKnockoutSetup();            // 215
    virtual void AssignMovementAttributes();       // 216
    virtual void SelectKnockoutAnim(int number) = 0;  // 217
    virtual void DoSummonAttack() = 0;             // 218
    virtual int IsSummoning() const = 0;           // 219
    virtual void BouncePlayer() = 0;               // 220

    // The functions of the mode table
    static void EnterFlinch(CActor& actor);
    static void AdvanceFlinch(CActor& actor, float time);
    static void ExitFlinch(CActor& actor);
    static void EnterLaugh(CActor& actor);
    static void AdvanceLaugh(CActor& actor, float time);
    static void ExitLaugh(CActor& actor);
    static void EnterComeOn(CActor& actor);
    static void AdvanceComeOn(CActor& actor, float time);
    static void ExitComeOn(CActor& actor);
    static void EnterPreAttack(CActor& actor);
    static void AdvancePreAttack(CActor& actor, float time);
    static void ExitPreAttack(CActor& actor);
    static void EnterPresummon(CActor& actor);
    static void AdvancePresummon(CActor& actor, float time);
    static void ExitPresummon(CActor& actor);
    static void EnterKnockout3(CActor& actor);
    static void AdvanceKnockout3(CActor& actor, float time);
    static void ExitKnockout3(CActor& actor);
    static void EnterBellyBounce(CActor& actor);
    static void AdvanceBellyBounce(CActor& actor, float time);
    static void ExitBellyBounce(CActor& actor);

    void EnterFlinchMode();
    void AdvanceFlinchMode(float time);
    void ExitFlinchMode();
    void EnterLaughMode();
    void AdvanceLaughMode(float time);
    void ExitLaughMode();
    void EnterComeOnMode();
    void AdvanceComeOnMode(float time);
    void ExitComeOnMode();
    void EnterPreAttackMode();
    void AdvancePreAttackMode(float time);
    void ExitPreAttackMode();
    void EnterPresummonMode();
    void AdvancePresummonMode(float time);
    void ExitPresummonMode();
    void EnterKnockout3Mode();
    void AdvanceKnockout3Mode(float time);
    void ExitKnockout3Mode();
    void EnterBellyBounceMode();
    void AdvanceBellyBounceMode(float time);
    void ExitBellyBounceMode();

    int DoBellyBounce();
    int DoDashAttack();
    int IsCloseToEdgeAndFacingAwayFromCenter(float margin) const;
    void EndRound(int sumoWins, int isLastRound);
    int IgnorePlayerOutsideOfRing() const;

    // Inline functions. INFERRED: the names
    const CRegion* Ring() const { return reinterpret_cast<const CRegion*>(m_ring()); }
    int PlayerIsBehind() const;
    int ParseSumoProperty(CTextFileParser& parser);
    void AssignRoundAttributes();

    // Three values each: for the first round, after one knockout, after two
    CEmptyActorRef m_ring;           // 1408: the region "RingBounds"
    float m_savedMass;               // 1420: while its mass is 0
    float m_movingSpeeds[3];         // 1424: properties "ims", "sak1", "sak2"
    float m_roundMovingSpeed;        // 1436
    float m_turningSpeeds[3];        // 1440: properties "its", "tsak1", "tsak2"
    float m_roundTurningSpeed;       // 1452
    float m_dashSpeeds[3];           // 1456: properties "idas", "dasafk", "dasask"
    float m_roundDashSpeed;          // 1468
    int m_escapeChance;              // 1472: in percent; to turn when the player is behind it and the edge is near
    float m_dashBounceBackScale;     // 1476: property "dapbbm"
    float m_nudgeInRing;             // 1480: property "oasnbm"
    float m_timeSinceBounce;         // 1484: the player can act again after half a second; negative when it does not count
    int m_roundsWon;                 // 1488
    int m_knockouts;                 // 1492: rounds that it lost
    vector3 m_dashTarget;            // 1496
    CAngleBetween m_playerAngle;     // 1508
    CRandomPeriod m_dashPeriod;      // 1524: properties "btfl", "rtfl"
    CRandomPeriod m_summonPeriod;    // 1540: properties "btfs", "rtfs"
    CRandomPeriod m_comeOnPeriod;    // 1556
    int m_isFighting;                // 1572: since the message "RoundStarted"
    int m_isInRing;                  // 1576
    int m_playerIsInRing;            // 1580
    int m_canBePushedOut;            // 1584: after a hit from behind, or while it dashes
    int m_hasHitPlayer;              // 1588
    int m_tauntsBeforeApproach;      // 1592
    int m_roundIsLost;               // 1596: by the player
    int m_canBellyBounce;            // 1600
    int m_playerHasEntered;          // 1604: is in the history of the game
};

// The first form: pulls the player near, lifts the player up and throws the player.
class CSumo1 : public CSumo {
public:
    CSumo1(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSumo1();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Begin();
    virtual int HandleMessage(CActor* from, int message, const void* first, const void* second);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual void ExitTauntMode();
    virtual void InitializeData();
    virtual int HasSumoWon() const;
    virtual int IsKnockoutMode(int mode) const;
    virtual void CommonKnockoutSetup();
    virtual void SelectKnockoutAnim(int number);
    virtual void DoSummonAttack();
    virtual int IsSummoning() const;
    virtual void BouncePlayer();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterPickup(CActor& actor);
    static void AdvancePickup(CActor& actor, float time);
    static void ExitPickup(CActor& actor);
    static void EnterToss(CActor& actor);
    static void AdvanceToss(CActor& actor, float time);
    static void ExitToss(CActor& actor);
    static void EnterPunch(CActor& actor);
    static void AdvancePunch(CActor& actor, float time);
    static void ExitPunch(CActor& actor);
    static void EnterKnockout(CActor& actor);
    static void AdvanceKnockout(CActor& actor, float time);
    static void ExitKnockout(CActor& actor);
    static void EnterKnockout2(CActor& actor);
    static void AdvanceKnockout2(CActor& actor, float time);
    static void ExitKnockout2(CActor& actor);
    static void EnterSummonPlayer(CActor& actor);
    static void AdvanceSummonPlayer(CActor& actor, float time);
    static void ExitSummonPlayer(CActor& actor);

    void EnterPickupMode();
    void AdvancePickupMode(float time);
    void ExitPickupMode();
    void EnterTossMode();
    void AdvanceTossMode(float time);
    void ExitTossMode();
    void EnterPunchMode();
    void AdvancePunchMode(float time);
    void ExitPunchMode();
    void EnterKnockoutMode();
    void AdvanceKnockoutMode(float time);
    void ExitKnockoutMode();
    void EnterKnockout2Mode();
    void AdvanceKnockout2Mode(float time);
    void ExitKnockout2Mode();
    void EnterSummonPlayerMode();
    void AdvanceSummonPlayerMode(float time);
    void ExitSummonPlayerMode();

    void ApplySummonPlayerForce() const;

    CEmptyActorRef m_interface;      // 1608: "sumo interface history controller", shows the score
    CEmptyActorRef m_ringCollision;  // 1620: "sumo_collision"
    float m_summonDelay;             // 1632: negative when it is over
    float m_summonTime;              // 1636
    float m_maximumSummonTime;       // 1640: property "msat"
    float m_holdTime;                // 1644
    float m_maximumHoldTime;         // 1648: property "bht"
    float m_summonForce;             // 1652: property "sf"
    int m_roundHasEnded;             // 1656

    static ActorRef m_pSumo;
};

// The second form: makes rocks and throws them.
class CSumo2 : public CSumo {
public:
    CSumo2(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSumo2();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void InitializeData();
    virtual int HasSumoWon() const;
    virtual int IsKnockoutMode(int mode) const;
    virtual void AssignMovementAttributes();
    virtual void SelectKnockoutAnim(int number);
    virtual void DoSummonAttack();
    virtual int IsSummoning() const;
    virtual void BouncePlayer();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterEdgeGrab(CActor& actor);
    static void AdvanceEdgeGrab(CActor& actor, float time);
    static void ExitEdgeGrab(CActor& actor);
    static void EnterSummonRock(CActor& actor);
    static void AdvanceSummonRock(CActor& actor, float time);
    static void ExitSummonRock(CActor& actor);
    static void EnterThrowRock(CActor& actor);
    static void AdvanceThrowRock(CActor& actor, float time);
    static void ExitThrowRock(CActor& actor);

    void EnterEdgeGrabMode();
    void AdvanceEdgeGrabMode(float time);
    void ExitEdgeGrabMode();
    void EnterSummonRockMode();
    void AdvanceSummonRockMode(float time);
    void ExitSummonRockMode();
    void EnterThrowRockMode();
    void AdvanceThrowRockMode(float time);
    void ExitThrowRockMode();

    int m_rockCount;               // 1608: 2 to 4 in one attack
    int m_rocksThrown;             // 1612
    float m_lastMovingSpeed;       // 1616: property "sak3", after three knockouts
    float m_lastTurningSpeed;      // 1620: property "tsak3"
    float m_lastDashSpeed;         // 1624: property "dasatk"
};

class CBaseYabu : public CBossCreature {
public:
    CBaseYabu(const char* name, const char* className, const char* geometryFileName)
        : CBossCreature(name, className, geometryFileName), m_point(0) {
        m_collidesWithPlayer = 0;
        m_hasFixedNudges = 1;
    }
    virtual ~CBaseYabu();
    virtual void Begin();

    vector3 m_points[6];  // 1408: where it can stand; Begin takes them from actors of the level
    int m_point;          // 1480: number of the point where it is
};

class CBaseNormalYabu : public CBaseYabu {
public:
    CBaseNormalYabu(const char* name, const char* className, const char* geometryFileName);
    virtual ~CBaseNormalYabu();

    void GetReappearPoint(vector3& point);

    int unknown1488[6];
    int unknown1512;
    int unknown1516;
    int unknown1520;
    int unknown1524;
    int unknown1528[6];
    CFireballCounter m_fireballs;  // 1552
};

class CNormalYabu2 : public CBaseNormalYabu {
public:
    CNormalYabu2(const char* name, const char* className, const char* geometryFileName);
    virtual ~CNormalYabu2();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;

    // Follows the player.
    class CYabuBigFireball : public CCreature {
    public:
        CYabuBigFireball(const char* name, const char* className, const char* geometryFileName);
        virtual ~CYabuBigFireball();
        virtual void Setup();
        virtual int BounceAndDamagePlayerOnCollision() const;
        virtual float MovingSpeed() const;

        CActor* m_player;           // 1400
        vector3 m_lastPosition;     // 1404: of the player
        ActorRef m_owner;           // 1416
        unsigned char unknown1428;
        unsigned char m_isFast;     // 1429
        unsigned char unknown1430;
    };
};

class CMonsterYabu : public CBaseYabu {
public:
    typedef x_std::pair<float, float> Range;

    CMonsterYabu(const char* name, const char* className, const char* geometryFileName);
    virtual ~CMonsterYabu();

    void AdvanceAttackLandMode(float time);
    void ExitAttackLandMode();
    void EnterAttackInhaleMode();
    void AdvanceAttackInhaleMode(float time);
    void ExitAttackInhaleMode();
    void EnterAttackFireBreatheMode();
    void AdvanceAttackFireBreatheMode(float time);
    void ExitAttackFireBreatheMode();
    void EnterSlapHitMode();
    void AdvanceSlapHitMode(float time);
    void ExitSlapHitMode();
    void EnterSlapMissMode();
    void ExitSlapMissMode();
    void EnterHitInFaceMode();
    void AdvanceHitInFaceMode(float time);
    void ExitHitInFaceMode();
    void EnterHitInAssMode();
    void AdvanceHitInAssMode(float time);
    void ExitHitInAssMode();
    void EnterOnBackMode();
    void AdvanceOnBackMode(float time);
    void ExitOnBackMode();
    void EnterHitReactionMode();
    void AdvanceHitReactionMode(float time);
    void AdvanceJumpTurnMode(float time);
    void ExitJumpTurnMode();
    void ExitHitReactionMode();

    float FlatDistanceSquaredToPlayer() const {
        CActor* player = Player__6CLevelCFi(m_level, 0);
        float x = m_position.x - player->m_position.x;
        float z = m_position.z - player->m_position.z;
        return x * x + z * z;
    }
    int TryRangedAttack(float maximumAngle);
    int TryCloseAttack();

    char unknown1488[64];
    CHeadTurn m_headTurn;          // 1552
    CRandomPeriod unknown1600;
    CRandomPeriod unknown1616;
    CRandomPeriod unknown1632;
    CRandomPeriod m_attackPeriod;  // 1648
    CAngleBetween m_playerAngle;   // 1664
    float unknown1680;
    int unknown1684;
    float unknown1688;
    int unknown1692;
    int m_hitCount;                // 1696
    int m_repeats;                 // 1700
    int unknown1704;
    CHealthTable<5> m_animationSpeeds;  // 1708
    CHealthTable<5> m_turningSpeeds;    // 1728
    CHealthTable<5> unknown1748;
    CHealthTable<5> m_waitTimes;        // 1768
    Range unknown1788[5];
    Range unknown1828[5];
    vector3 unknown1868;
    unsigned char m_attacksNext;   // 1880
    unsigned char m_wasInterrupted;  // 1881
    unsigned char m_isAlmostDead;  // 1882
    unsigned char m_isCharging;    // 1883
};

}

#ifdef TARGET_GC
#define BOSS_OFFSET(type, member, offset) \
    typedef char type##_##member##_is_at_##offset[(unsigned int)&reinterpret_cast<Bosses::type*>(0)->member == offset ? 1 : -1]
BOSS_OFFSET(CMummy, m_ignoresNextHit, 1432);
BOSS_OFFSET(CMummyBall, m_ballTimeVariations, 1484);
BOSS_OFFSET(CSumo, m_playerHasEntered, 1604);
BOSS_OFFSET(CSumo1, m_roundHasEnded, 1656);
BOSS_OFFSET(CSumo2, m_lastDashSpeed, 1624);
BOSS_OFFSET(CBaseYabu, m_point, 1480);
BOSS_OFFSET(CBaseNormalYabu, m_fireballs, 1552);
BOSS_OFFSET(CMonsterYabu, m_playerAngle, 1664);
BOSS_OFFSET(CMonsterYabu, m_waitTimes, 1768);
BOSS_OFFSET(CMonsterYabu, m_isCharging, 1883);
#undef BOSS_OFFSET
#endif

#endif
