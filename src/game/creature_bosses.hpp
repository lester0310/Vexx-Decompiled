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
    void Set(float period, float variation) {
        m_period = period;
        m_variation = variation;
    }

    float m_period;
    float m_variation;
    float m_length;
    float m_elapsed;
};

// The turning limits of the head and its angles: x is the pitch, y the yaw
struct CHeadTurn {
    CHeadTurn(const vector3& low, const vector3& high)
        : m_low(low), m_high(high), m_current(0.0f, 0.0f, 0.0f), m_position(0.0f, 0.0f, 0.0f) {}

    vector3 m_low;
    vector3 m_high;
    vector3 m_current;
    vector3 m_position;  // 36: of the head in the world, when it was turned last
};

// One value for each health point that is left
template <int N>
struct CHealthTable {
    float At(int index) const { return m_values[index]; }
    float& operator[](int index) { return m_values[index]; }

    float m_values[N];
};

// The same, filled when it is made
extern "C" void fill_Pf_f___5x_stdFPfPfRCf(float* first, float* last, const float& value);  // x_std::fill
template <int N>
struct CFilledTable {
    CFilledTable(float value) { fill_Pf_f___5x_stdFPfPfRCf(m_values, m_values + N, value); }

    float m_values[N];
};

// A reference to an actor that is empty when it is made. INFERRED: the name
class CEmptyActorRef : public ActorRef {
public:
    CEmptyActorRef() __asm__("__t8safe_ptr1Z6CActor");
    ~CEmptyActorRef() __asm__("_._t8safe_ptr1Z6CActor");
    bool IsSet() const { return m_target != 0; }
    int IsEmpty() const { return m_target == 0; }
};

// Small functions that the bosses share. INFERRED: the names
extern "C" {
int size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(const void*);
CActor* Region__6CActorCFi(const CActor*, int number);
}
inline int RegionCountOf(const CActor* actor) {
    return actor->m_associates.Get() ? size__CQ25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor(actor->m_associates->m_regions) : 0;
}
// The next two take an int in retail. INFERRED: that they are functions, and the names
inline void SetTouchesPlayer(CCreature* creature, int touches) { creature->m_collidesWithPlayer = touches; }
inline void SetFixedNudges(CCreature* creature, int isFixed) { creature->m_hasFixedNudges = isFixed; }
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
    CBaseMummy(const char* name, const char* className, const char* geometryFileName);
    virtual ~CBaseMummy() = 0;
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual void Setup();
    virtual void HandleBeingHurt();
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual void DetectAndTargetPlayer();

    // The bodies of Update, HandleHey and Setup. The compiler expanded them in the functions of the derived classes too.

    int m_playerIsInArena;  // 1408: the region says "Entered" and "Exited"
    CRegion* m_arena;       // 1412: the region "ArenaBounds"
};

// Retail has no separate copies of these two, and no trace of them; the PS2 build has both. The game runs the copies that are expanded in the derived classes.
inline STRIPPED_BY_LINKER CBaseMummy::CBaseMummy(const char* name, const char* className, const char* geometryFileName)
    : CBossCreature(name, className, geometryFileName), m_playerIsInArena(0), m_arena(0) {
    m_reportsFailedSteps = 0;
    m_hasFixedNudges = 1;
}
inline STRIPPED_BY_LINKER CBaseMummy::~CBaseMummy() {}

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
    void ExitStunnedMode();  // slot 179, ExitStunnedMode in CCreature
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

    float GetMummyBallAttackTime() const;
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
    void ExitStunnedMode();  // slot 179, ExitStunnedMode in CCreature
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
    int PlayerIsBehind() const;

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

// A reference to an actor whose constructor and destructor are expanded. INFERRED: the name
class CSumoReference : public ActorRef {
public:
    CSumoReference() {
        m_links[1] = 0;
        m_links[0] = 0;
        m_target = 0;
    }
    ~CSumoReference() {
        if (!m_target) return;
        ActorRef* next = static_cast<ActorRef*>(m_links[0]);
        ActorRef* previous = static_cast<ActorRef*>(m_links[1]);
        next->m_links[1] = previous;
        previous->m_links[0] = next;
    }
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

    static CSumoReference m_pSumo;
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

// What all forms of Yabu share
class CBaseYabu : public CBossCreature {
public:
    CBaseYabu(const char* name, const char* className, const char* geometryFileName)
        : CBossCreature(name, className, geometryFileName), m_point(0) {
        m_collidesWithPlayer = 0;
        SetFixedNudges(this, 1);
    }
    virtual ~CBaseYabu();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Begin();
    virtual void HandleDamage(CDamageInfo& damage, int option);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void HandleBeingHurt();
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual void DetectAndTargetPlayer();
    virtual int ShouldIgnoreObstacleHandling() const;

    int ParseBaseYabuProperty(CTextFileParser& parser);  // INFERRED: inline

    const vector3& Point(int number) const { return m_points[number]; }  // INFERRED: the name

    vector3 m_points[6];  // 1408: where it can stand; Begin takes them from actors of the level
    int m_point;          // 1480: number of the point where it is

    static ActorRef m_pCitadelRegion;  // the region "CitadelBounds", where the fight takes place
};

// Yabu in the shape of a man. He makes shadow wraiths, and disappears and comes back at another point.
class CBaseNormalYabu : public CBaseYabu {
public:
    // A shadow wraith that Yabu makes. It waits until Yabu sends it.
    class CBaseYabuShadowWraith : public CBaseShadowWraith {
    public:
        CBaseYabuShadowWraith(const char* name, const char* className, const char* geometryFileName)
            : CBaseShadowWraith(name, className, geometryFileName), m_yabu(0), m_waits(1) {}
        virtual ~CBaseYabuShadowWraith();
        virtual int ParseProperty(CTextFileParser& parser);
        virtual const CActorModeInfo* ModeTable() const;
        virtual const CActorModeInfoList* ModeHierarchy() const;
        virtual int EnterAttackOrNextBestMode();
        virtual void HandleBeingHurt();
        virtual int DoStunned();
        virtual int DoRecover();
        virtual int ShouldIgnoreObstacleHandling() const;
        virtual void EnterIdleMode();
        virtual void AdvanceIdleMode(float time);
        virtual void ExitIdleMode();
        virtual void ExitApproachMode();
        virtual void HandleSuccessfulAttack();

        // Inline functions. INFERRED: the names
    int ParseBaseShadowProperty(CTextFileParser& parser);
    void SetYabu(CActor* yabu, float ignorePlayerTime) {
        m_ignorePlayerTimeLeft = ignorePlayerTime;
        m_yabu.Link(yabu);
    }

        CLinkedActorRef m_yabu;  // 1432: Yabu, who made it
        int m_waits;             // 1444
    };

    // The shadow wraith that attacks the player
    class CYabuShadowWraith : public CBaseYabuShadowWraith {
    public:
        CYabuShadowWraith(const char* name, const char* className, const char* geometryFileName)
            : CBaseYabuShadowWraith(name, className, geometryFileName) {
            m_nudgeScale = 0.0f;
            m_nudgeScaleRate = 0.0f;
        }
        virtual ~CYabuShadowWraith();
        virtual void Update(float time);
        virtual int ParseProperty(CTextFileParser& parser);
        virtual void HandleDeath();
        virtual const CActorModeInfo* ModeTable() const;
        virtual const CActorModeInfoList* ModeHierarchy() const;
        virtual int EnterPatrolOrNextBestMode();
        virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
        virtual void PickNewPatrolTarget(const vector3* point);
        virtual void AdvanceIdleMode(float time);
        virtual void EnterPatrolMode();
        virtual void AdvancePatrolMode(float time);
        virtual void EnterApproachMode();
        virtual void AdvanceApproachMode(float time);
        virtual void EnterFlankMode();
        virtual void AdvanceFlankMode(float time);
        virtual void ExitFlankMode();
        virtual void HandleSuccessfulAttack();

        static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    };

    // The wraiths, with a time for each: how long it still waits after Yabu sent it; negative when it does not count.
    // The library has its functions.
    class CWraithList {
    public:
        struct Allocator {
            Allocator() {}
            Allocator(const Allocator&) {}
        };
        struct Node {
            Node* m_next;
            Node* m_previous;
            ActorRef m_actor;
            float m_time;
        };
        struct Position {
            Node* m_node;

            int operator!=(const Position& other) const { return m_node != other.m_node; }
            Position& operator++() {
                m_node = m_node->m_next;
                return *this;
            }
        };

        CWraithList(const Allocator& allocator = Allocator()) __asm__("fn_80254CC8");
        Position Begin() __asm__("begin_yabu_list");
        Position End() __asm__("end_yabu_list");
        Position Erase(Position position) __asm__("erase_yabu_list");
        float* Add(CActor* actor) __asm__("Add_ActorInfoList");
        int IsEmpty() const __asm__("empty_yabu_list");
        unsigned int Size() const __asm__("size_list_safe");
        static const ActorRef& Ref(const Position& position) { return position.m_node->m_actor; }  // INFERRED: the name
        static CActor* Actor(const Position& position) __asm__("Actor_safe");
        static float* Info(const Position& position) __asm__("Info_safe");

        int words[5];
    };

    CBaseNormalYabu(const char* name, const char* className, const char* geometryFileName)
        : CBaseYabu(name, className, geometryFileName), m_hiddenTime(-1.0f), m_summonsLeft(-1), m_wraithCount(0), m_roundsDone(0), m_rounds(0),
          m_summonCount(0), m_canTaunt(1), m_wraithsCanBeHurt(0), m_wraithsAreSent(0), m_willDisappear(0), m_isLowered(0) {
        m_privateSettings |= kParticlesAreIndependent;
    }
    virtual ~CBaseNormalYabu();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void HandleAllResourcesLoaded(CGeometry* geometry);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void EnterIdleMode();
    virtual void AdvanceIdleMode(float time);
    virtual void ExitIdleMode();
    virtual void EnterTauntMode();
    virtual void AdvanceTauntMode(float time);
    virtual void ExitTauntMode();

    // The slots after those of CCreature
    virtual void EnterIdle2Mode();                      // 212
    virtual void AdvanceIdle2Mode(float time);          // 213
    virtual void ExitIdle2Mode();                       // 214
    virtual void EnterDisappearMode();                  // 215
    virtual void AdvanceDisappearMode(float time);      // 216
    virtual void ExitDisappearMode();                   // 217
    virtual void EnterReappearMode() = 0;               // 218
    virtual void AdvanceReappearMode(float time) = 0;   // 219
    virtual void ExitReappearMode() = 0;                // 220
    virtual void EnterVictoryMode();                    // 221
    virtual void AdvanceVictoryMode(float time);        // 222
    virtual void ExitVictoryMode();                     // 223
    virtual void EnterInhibitPlayerMode();              // 224
    virtual void AdvanceInhibitPlayerMode(float time);  // 225
    virtual void ExitInhibitPlayerMode();               // 226
    virtual void EnterSummonWraithsMode();              // 227
    virtual void AdvanceSummonWraithsMode(float time);  // 228
    virtual void ExitSummonWraithsMode();               // 229
    virtual void EnterPointMode();                      // 230
    virtual void AdvancePointMode(float time);          // 231
    virtual void ExitPointMode();                       // 232
    virtual void EnterScreamMode();                     // 233
    virtual void AdvanceScreamMode(float time);         // 234
    virtual void ExitScreamMode();                      // 235
    virtual int AllYabuSpawnDead() const;               // 236
    virtual int CanInhibitPlayer() const = 0;           // 237
    virtual void HandleSummonDefeat() = 0;              // 238
    virtual void HandleEndOfSummonAttack() = 0;         // 239

    // The functions of the mode table
    static void EnterInhibitPlayer(CActor& actor);
    static void AdvanceInhibitPlayer(CActor& actor, float time);
    static void ExitInhibitPlayer(CActor& actor);
    static void EnterSummonWraiths(CActor& actor);
    static void AdvanceSummonWraiths(CActor& actor, float time);
    static void ExitSummonWraiths(CActor& actor);
    static void EnterPoint(CActor& actor);
    static void AdvancePoint(CActor& actor, float time);
    static void ExitPoint(CActor& actor);
    static void EnterScream(CActor& actor);
    static void AdvanceScream(CActor& actor, float time);
    static void ExitScream(CActor& actor);
    static void EnterIdle2(CActor& actor);
    static void AdvanceIdle2(CActor& actor, float time);
    static void ExitIdle2(CActor& actor);
    static void EnterDisappear(CActor& actor);
    static void AdvanceDisappear(CActor& actor, float time);
    static void ExitDisappear(CActor& actor);
    static void EnterReappear(CActor& actor);
    static void AdvanceReappear(CActor& actor, float time);
    static void ExitReappear(CActor& actor);
    static void EnterVictory(CActor& actor);
    static void AdvanceVictory(CActor& actor, float time);
    static void ExitVictory(CActor& actor);

    void GetReappearPoint(vector3& point);
    int SpawnShadowWraiths(const vector3& direction);
    void SpawnShadowLegion(const vector3& direction);
    void StartSpawnApproachTimers();

    // Inline functions. INFERRED: the names
    int ParseNormalYabuProperty(CTextFileParser& parser);
    void SendWraiths();
    void HideInGround(float time);
    void HideNow();
    bool HasNoWraiths() const { return m_wraiths.IsEmpty() && m_summonsLeft <= 0; }
    void WatchWraiths();

    float m_hiddenTime;       // 1488: until it comes back; negative when it is not picked
    CWraithList m_wraiths;    // 1492
    int m_summonsLeft;        // 1512: negative before the first one
    int m_wraithCount;        // 1516: of the last summon
    int m_roundsDone;         // 1520: how often all wraiths were beaten
    int m_rounds;             // 1524: that it takes
    int m_summonCount;        // 1528: in each round
    int m_canTaunt;           // 1532: after a hit of the player
    int m_wraithsCanBeHurt;   // 1536
    int m_wraithsAreSent;     // 1540: the animation said so
    int m_willDisappear;      // 1544
    int m_isLowered;          // 1548: 3 units, while nobody sees it
};

// The first form: throws small fireballs. When it is beaten, it becomes the monster.
class CNormalYabu1 : public CBaseNormalYabu {
public:
    // The shadow wraith that goes to the medallion
    class CYabuShadowWraith2 : public CBaseYabuShadowWraith {
    public:
        CYabuShadowWraith2(const char* name, const char* className, const char* geometryFileName)
            : CBaseYabuShadowWraith(name, className, geometryFileName) {
            SetTouchesPlayer(this, 0);
            m_climbs = 0;
        }
        virtual ~CYabuShadowWraith2();
        virtual int ParseProperty(CTextFileParser& parser);
        virtual const CActorModeInfo* ModeTable() const;
        virtual const CActorModeInfoList* ModeHierarchy() const;
        virtual int EnterPatrolOrNextBestMode();
        virtual void EnterApproachMode();
        virtual void AdvanceApproachMode(float time);
        virtual void AdvanceAttackMode(float time);

        static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    };

    // Falls from the sky near the player.
    class CYabuSmallFireball : public CActor {
    public:
        CYabuSmallFireball(const char* name, const char* className, const char* geometryFileName)
            : CActor(name, className, geometryFileName) {}
        virtual ~CYabuSmallFireball();
        virtual void Update(float time);
        virtual void Begin();

        static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    };

    CNormalYabu1(const char* name, const char* className, const char* geometryFileName);
    virtual ~CNormalYabu1();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Begin();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void AdvanceIdleMode(float time);
    virtual void AdvanceDieMode(float time);
    virtual void EnterDisappearMode();
    virtual void AdvanceDisappearMode(float time);
    virtual void EnterReappearMode();
    virtual void AdvanceReappearMode(float time);
    virtual void ExitReappearMode();
    virtual int CanInhibitPlayer() const;
    virtual void HandleSummonDefeat();
    virtual void HandleEndOfSummonAttack();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterBattleIntro(CActor& actor);
    static void AdvanceBattleIntro(CActor& actor, float time);
    static void ExitBattleIntro(CActor& actor);
    static void EnterThrowSmallFireball(CActor& actor);
    static void AdvanceThrowSmallFireball(CActor& actor, float time);
    static void ExitThrowSmallFireball(CActor& actor);
    static void EnterSummonWraithsToSelf(CActor& actor);
    static void AdvanceSummonWraithsToSelf(CActor& actor, float time);
    static void ExitSummonWraithsToSelf(CActor& actor);
    static void EnterSummonWraithsToSelf2(CActor& actor);
    static void AdvanceSummonWraithsToSelf2(CActor& actor, float time);
    static void ExitSummonWraithsToSelf2(CActor& actor);
    static void EnterSummonWraiths2(CActor& actor);
    static void AdvanceSummonWraiths2(CActor& actor, float time);
    static void ExitSummonWraiths2(CActor& actor);

    void EnterBattleIntroMode();
    void AdvanceBattleIntroMode(float time);
    void ExitBattleIntroMode();
    void EnterThrowSmallFireballMode();
    void AdvanceThrowSmallFireballMode(float time);
    void ExitThrowSmallFireballMode();
    void EnterSummonWraithsToSelfMode();
    void AdvanceSummonWraithsToSelfMode(float time);
    void ExitSummonWraithsToSelfMode();
    void EnterSummonWraithsToSelf2Mode();
    void AdvanceSummonWraithsToSelf2Mode(float time);
    void ExitSummonWraithsToSelf2Mode();
    void EnterSummonWraiths2Mode();
    void AdvanceSummonWraiths2Mode(float time);
    void ExitSummonWraiths2Mode();

    void TransformIntoMonsterYabu();

    CLinkedActorRef m_yourMom;     // 1552: the actor "Your Mom": where the player runs to before the fight
    CEmptyActorRef m_monster;      // 1564: the actor "MONSTERYABU"
    CEmptyActorRef m_secondYabu;   // 1576: the actor "DarkYabu2"
    vector3 m_reappearPoint;       // 1588
    CActor* m_medallion;           // 1600: the actor "YabuMedallion"
    int m_fireballsLeft;           // 1604
    int m_throwsLeft;              // 1608: of one attack; negative before it
    int m_hasThrownAll;            // 1612: since then it also throws while it waits
    CRandomPeriod m_throwPeriod;   // 1616
    float m_defeatTime;            // 1632: since the last wraith was beaten; negative before that
    unsigned char m_isDefeated;    // 1636
    unsigned char unknown1637;
    unsigned char m_fightIsInHistory;  // 1638

    static ActorRef m_pYabu;
};

// The last form: stands on pillars and throws big fireballs, which the player must hit back.
class CNormalYabu2 : public CBaseNormalYabu {
public:
    // Follows the player.
    class CYabuBigFireball : public CCreature {
    public:
        CYabuBigFireball(const char* name, const char* className, const char* geometryFileName)
            : CCreature(name, className, geometryFileName), m_player(0), m_goal(0.0f, 0.0f, 0.0f), m_yabu(0), m_isHitAway(0), m_isHitBack(0),
              m_isPastPlayer(0) {}
        virtual ~CYabuBigFireball();
        virtual void Update(float time);
        virtual void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);
        virtual void Setup();
        virtual int BounceAndDamagePlayerOnCollision() const;
        virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
        virtual float MovingSpeed() const;

        static CActor* Make(const char* name, const char* className, const char* geometryFileName);

        CActor* m_player;              // 1400: the actor that it follows, or 0
        vector3 m_goal;                // 1404: where it flies when it follows nobody
        CLinkedActorRef m_yabu;        // 1416
        unsigned char m_isHitAway;     // 1428: by the player, but not at Yabu
        unsigned char m_isHitBack;     // 1429: at Yabu
        unsigned char m_isPastPlayer;  // 1430: was near the player, and flies straight on
    };

    // The library has its functions.
    typedef x_std::pair<CActor*, CActor*> Pillar;  // the pillar, and the point on top of it
    class CPillars {
    public:
        CPillars(unsigned int count, Pillar value = Pillar(), const CWraithList::Allocator& allocator = CWraithList::Allocator()) __asm__("fn_80254E00");
        int IsEmpty() const { return m_last <= m_first; }
        int Size() const { return m_last - m_first; }
        Pillar& operator[](int number) { return m_first[number]; }
        void Erase(Pillar* pillar) __asm__("erase__Q25x_std96vector_Q25x_std23pair_P6CActor_P6CActor__Q25x_std44allocator_Q25x_std23pair_P6CActor_P6CActor___FPQ25x_std23pair_P6CActor_P6CActor_");

        int m_allocator;
        Pillar* m_first;
        Pillar* m_last;
        Pillar* m_end;
    };

    CNormalYabu2(const char* name, const char* className, const char* geometryFileName);
    virtual ~CNormalYabu2();
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Begin();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void HandleSpawnedActor(CActor& spawned);
    virtual void AdvanceIdleMode(float time);
    virtual void AdvanceIdle2Mode(float time);
    virtual void EnterDisappearMode();
    virtual void AdvanceDisappearMode(float time);
    virtual void EnterReappearMode();
    virtual void AdvanceReappearMode(float time);
    virtual void ExitReappearMode();
    virtual void AdvanceSummonWraithsMode(float time);
    virtual void AdvancePointMode(float time);
    virtual void AdvanceScreamMode(float time);
    virtual int AllYabuSpawnDead() const;
    virtual int CanInhibitPlayer() const;
    virtual void HandleSummonDefeat();
    virtual void HandleEndOfSummonAttack();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterMissingAmulet(CActor& actor);
    static void AdvanceMissingAmulet(CActor& actor, float time);
    static void ExitMissingAmulet(CActor& actor);
    static void EnterThrowBigFireball(CActor& actor);
    static void AdvanceThrowBigFireball(CActor& actor, float time);
    static void ExitThrowBigFireball(CActor& actor);
    static void EnterSummonColumn(CActor& actor);
    static void AdvanceSummonColumn(CActor& actor, float time);
    static void ExitSummonColumn(CActor& actor);
    static void EnterDeathReaction(CActor& actor);
    static void AdvanceDeathReaction(CActor& actor, float time);
    static void ExitDeathReaction(CActor& actor);

    void EnterMissingAmuletMode();
    void AdvanceMissingAmuletMode(float time);
    void ExitMissingAmuletMode();
    void EnterThrowBigFireballMode();
    void AdvanceThrowBigFireballMode(float time);
    void ExitThrowBigFireballMode();
    void EnterSummonColumnMode();
    void AdvanceSummonColumnMode(float time);
    void ExitSummonColumnMode();
    void EnterDeathReactionMode();
    void AdvanceDeathReactionMode(float time);
    void ExitDeathReactionMode();

    void PushPlayerFromPillar();  // INFERRED: the name
    void WatchPlayer();           // INFERRED: inline

    CPillars m_pillars;           // 1552: those that still stand
    Pillar* m_pillar;             // 1568: the one of now
    CActor* m_pillarPoint;        // 1572: the actor "pillarpoint"
    CLinkedActorRef m_fireball;   // 1576
    int m_missesAmulet;           // 1588: until the fight begins
    int m_makesWraiths;           // 1592: the first part of the fight
    int m_usesPillars;            // 1596: the second part
    int m_waitsForWraiths;        // 1600
    int m_pillarIsRaised;         // 1604
    int unknown1608;
};

// The second form: a monster with a medallion on its belly, which the player must hit.
class CMonsterYabu : public CBaseYabu {
public:
    typedef x_std::pair<float, float> Range;

    CMonsterYabu(const char* name, const char* className, const char* geometryFileName);
    virtual ~CMonsterYabu();
    virtual void Update(float time);
    virtual void HandleHey(CActor& caller, CActor* other, const char* message, float range);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual void HandleAllResourcesLoaded(CGeometry* geometry);
    virtual void HandleDamage(CDamageInfo& damage, int option);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void DetectPlayerAttack();
    virtual float MovingSpeed() const;
    virtual float TurningSpeed() const;
    virtual void HandleEndOfAnimationOverlay();
    virtual int IsAbleToLeaveStunModeToEnter(int mode) const;
    virtual void EnterIdleMode();
    virtual void AdvanceIdleMode(float time);
    virtual void ExitIdleMode();
    virtual void EnterApproachMode();
    virtual void AdvanceApproachMode(float time);
    virtual void ExitApproachMode();
    virtual void EnterFlankMode();
    virtual void AdvanceFlankMode(float time);
    virtual void ExitFlankMode();
    virtual void EnterStunnedMode();
    virtual void AdvanceStunnedMode(float time);
    void ExitStunnedMode();  // slot 179, ExitStunnedMode in CCreature
    virtual void EnterRecoverMode();
    virtual void AdvanceRecoverMode(float time);
    virtual void ExitRecoverMode();
    virtual void EnterTauntMode();
    virtual void AdvanceTauntMode(float time);
    virtual void ExitTauntMode();
    virtual void EnterDieMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    // The function of the head bone
    static const matrix4* HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor);

    // The functions of the mode table
    static void EnterArise(CActor& actor);
    static void AdvanceArise(CActor& actor, float time);
    static void ExitArise(CActor& actor);
    static void EnterAttackStab(CActor& actor);
    static void AdvanceAttackStab(CActor& actor, float time);
    static void ExitAttackStab(CActor& actor);
    static void EnterAttackSlap(CActor& actor);
    static void AdvanceAttackSlap(CActor& actor, float time);
    static void ExitAttackSlap(CActor& actor);
    static void EnterAttackSwatLeft(CActor& actor);
    static void AdvanceAttackSwatLeft(CActor& actor, float time);
    static void ExitAttackSwatLeft(CActor& actor);
    static void EnterAttackSwatRight(CActor& actor);
    static void AdvanceAttackSwatRight(CActor& actor, float time);
    static void ExitAttackSwatRight(CActor& actor);
    static void EnterSlapHit(CActor& actor);
    static void AdvanceSlapHit(CActor& actor, float time);
    static void ExitSlapHit(CActor& actor);
    static void EnterSlapMiss(CActor& actor);
    static void AdvanceSlapMiss(CActor& actor, float time);
    static void ExitSlapMiss(CActor& actor);
    static void EnterHitInFace(CActor& actor);
    static void AdvanceHitInFace(CActor& actor, float time);
    static void ExitHitInFace(CActor& actor);
    static void EnterHitInAss(CActor& actor);
    static void AdvanceHitInAss(CActor& actor, float time);
    static void ExitHitInAss(CActor& actor);
    static void EnterOnBack(CActor& actor);
    static void AdvanceOnBack(CActor& actor, float time);
    static void ExitOnBack(CActor& actor);
    static void EnterHitReaction(CActor& actor);
    static void AdvanceHitReaction(CActor& actor, float time);
    static void ExitHitReaction(CActor& actor);
    static void EnterAttackJump(CActor& actor);
    static void AdvanceAttackJump(CActor& actor, float time);
    static void ExitAttackJump(CActor& actor);
    static void EnterAttackLand(CActor& actor);
    static void AdvanceAttackLand(CActor& actor, float time);
    static void ExitAttackLand(CActor& actor);
    static void EnterAttackInhale(CActor& actor);
    static void AdvanceAttackInhale(CActor& actor, float time);
    static void ExitAttackInhale(CActor& actor);
    static void EnterAttackFireBreathe(CActor& actor);
    static void AdvanceAttackFireBreathe(CActor& actor, float time);
    static void ExitAttackFireBreathe(CActor& actor);
    static void EnterJumpTurn(CActor& actor);
    static void AdvanceJumpTurn(CActor& actor, float time);
    static void ExitJumpTurn(CActor& actor);

    void EnterAriseMode();
    void AdvanceAriseMode(float time);
    void ExitAriseMode();
    void EnterAttackStabMode();
    void AdvanceAttackStabMode(float time);
    void ExitAttackStabMode();
    void EnterAttackSlapMode();
    void AdvanceAttackSlapMode(float time);
    void ExitAttackSlapMode();
    void EnterAttackSwatLeftMode();
    void AdvanceAttackSwatLeftMode(float time);
    void ExitAttackSwatLeftMode();
    void EnterAttackSwatRightMode();
    void AdvanceAttackSwatRightMode(float time);
    void ExitAttackSwatRightMode();
    void EnterSlapHitMode();
    void AdvanceSlapHitMode(float time);
    void ExitSlapHitMode();
    void EnterSlapMissMode();
    void AdvanceSlapMissMode(float time);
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
    void ExitHitReactionMode();
    void EnterAttackJumpMode();
    void AdvanceAttackJumpMode(float time);
    void ExitAttackJumpMode();
    void EnterAttackLandMode();
    void AdvanceAttackLandMode(float time);
    void ExitAttackLandMode();
    void EnterAttackInhaleMode();
    void AdvanceAttackInhaleMode(float time);
    void ExitAttackInhaleMode();
    void EnterAttackFireBreatheMode();
    void AdvanceAttackFireBreatheMode(float time);
    void ExitAttackFireBreatheMode();
    void EnterJumpTurnMode();
    void AdvanceJumpTurnMode(float time);
    void ExitJumpTurnMode();

    int AttemptAttack();
    int DoFireballAttack();
    int AttemptSlapAttack(float maximumAngle);
    int AttemptStabAttack();

    // Inline functions. INFERRED: the names
    void PickPeriods();
    const Range& RangeNow(const Range* ranges) const;
    int HealthIndex() const;
    float ValueNow(const CHealthTable<5>& table) const;
    float FlatDistanceSquaredToPlayer() const {
        CActor* player = Player__6CLevelCFi(m_level, 0);
        float x = m_position.x - player->m_position.x;
        float z = m_position.z - player->m_position.z;
        return x * x + z * z;
    }
    int TryRangedAttack(float maximumAngle);
    int TryCloseAttack();

    matrix4 m_headMatrix;          // 1488: HeadTrackCallBack returns it
    CHeadTurn m_headTurn;          // 1552
    CRandomPeriod m_approachPeriod;  // 1600
    CRandomPeriod m_stabPeriod;      // 1616
    CRandomPeriod m_slapPeriod;      // 1632
    CRandomPeriod m_firePeriod;      // 1648
    CAngleBetween m_playerAngle;   // 1664
    float m_jumpTime;              // 1680: since it is above the screen; negative before that
    int unknown1684;               // 8 in the mode Flank
    float m_flankTimer;            // 1688: negative when it does not count
    int m_mouth;                   // 1692: number of the hot point "inhale"
    int m_hitCount;                // 1696
    int m_repeats;                 // 1700
    int m_quickTurns;              // 1704: turns with an attack in a row
    CHealthTable<5> m_animationSpeeds;  // 1708
    CHealthTable<5> m_turningSpeeds;    // 1728
    CHealthTable<5> m_stunnedTimes;     // 1748
    CHealthTable<5> m_waitTimes;        // 1768
    Range m_stabPeriods[5];             // 1788: the period and its variation, by health
    Range m_firePeriods[5];             // 1828
    vector3 m_jump;                // 1868: how far it jumps when m_attacksNext is set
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
BOSS_OFFSET(CBaseNormalYabu, m_isLowered, 1548);
BOSS_OFFSET(CNormalYabu1, m_fightIsInHistory, 1638);
BOSS_OFFSET(CNormalYabu2, unknown1608, 1608);
BOSS_OFFSET(CMonsterYabu, m_playerAngle, 1664);
BOSS_OFFSET(CMonsterYabu, m_waitTimes, 1768);
BOSS_OFFSET(CMonsterYabu, m_isCharging, 1883);
#undef BOSS_OFFSET
#endif

#endif
