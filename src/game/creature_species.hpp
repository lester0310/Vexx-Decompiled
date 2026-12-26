#ifndef GAME_CREATURE_SPECIES_HPP
#define GAME_CREATURE_SPECIES_HPP

// The enemies that are made from CCreature. Class names: the symbols of the PS2 build. Overrides: the retail method table of each class.
//
// A comment "PS2: X" gives the PS2 name of a function that still has its address as its name; class, order and code agree.
// Each class declares its destructor first. Where no file defines it, the compiler puts the method table into the file that defines the
// first virtual function, and retail has the tables in another place (step 5b). Where a file defines the destructor, the compiler makes the table there,
// and the build compares it.
#include "game/creature_class.hpp"
#include "game/recent_player_attacks.hpp"

// For a constructor or another function whose separate copy, which nothing calls, was removed by the original linker. The compiler writes that copy next to the method table, and
// symfix.py removes it. Exception in AGENTS.md, for the creature files. A port leaves MATCHING_BUILD undefined and has ordinary constructors.
#ifdef MATCHING_BUILD
#define STRIPPED_BY_LINKER __attribute__((section(".stripped")))
#else
#define STRIPPED_BY_LINKER
#endif

// The enemies react to the attacks of the player. These are the only fields of CPlayerObject that they read. The shared class of the
// player can replace this one.
class CAttackingPlayer : public CActor {
public:
    char unknown616[784];
    ActorRef m_heldActor;  // 1400: INFERRED
    char unknown1412[568];
    int m_attackKind;    // 1980: PlayerAttackType, 0 for none
    int m_attackNumber;  // 1984
    int unknown1988;
    CRecentPlayerAttacks m_recentAttacks;  // 1992
    char unknown2024[76];
    float m_touchTime;   // 2100: cannot be touched while it is above 0. INFERRED: the name
    char unknown2104[116];
    int m_bounceKind;    // 2220
    char unknown2224[428];
    unsigned int m_allowedActions;  // 2652: one bit for each action, 0x7FFFFFFF for all
    char unknown2656[720];
    int m_isJumpHeld;    // 3376: INFERRED
};
inline CCreature* Player(const CActor* actor) { return static_cast<CCreature*>(Player__6CLevelCFi(actor->m_level, 0)); }
inline const CAttackingPlayer& Attacker(const CActor& player) { return static_cast<const CAttackingPlayer&>(player); }

// The simplest enemy: no field and no mode of its own
class CSimpleCreature : public CCreature {
public:
    CSimpleCreature(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSimpleCreature();

    virtual void Update(float time);                    // 2
    virtual const CActorModeInfo* ModeTable() const;    // 74
    virtual const CActorModeInfoList* ModeHierarchy() const;  // 75
    virtual int ParseProperty(CTextFileParser& parser);  // 46

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    static const CActorModeInfo m_ModeTable[];
    static const CActorModeInfoList m_ModeHierarchy;
};

// The base of the bosses. __dt__Q26Bosses9CBaseYabuFv of the PS2 build calls the destructor of this class.
class CBossCreature : public CCreature {
public:
    CBossCreature(const char* name, const char* className, const char* geometryFileName);
    virtual ~CBossCreature() = 0;  // pure in the retail method table

    virtual void Render();  // 5

    int m_drawsShadow;  // 1400; the alignment makes the class 1408 bytes long
};

// Blows the player away or sucks the player in, in a cone in front of it.
class CSnuffle : public CCreature {
public:
    CSnuffle(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSnuffle();

    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual int DoAttack();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterSuck(CActor& actor);
    static void AdvanceSuck(CActor& actor, float time);
    static void ExitSuck(CActor& actor);
    static void EnterBlow(CActor& actor);
    static void AdvanceBlow(CActor& actor, float time);
    static void ExitBlow(CActor& actor);

    void ApplySuckBlowForce();
    void EnterSuckMode();
    void AdvanceSuckMode(float time);
    void ExitSuckMode();
    void EnterBlowMode();
    void AdvanceBlowMode(float time);
    void ExitBlowMode();

    float m_blowTime;     // 1400: property "sbtm"
    float m_radius;       // 1404: property "sbrd"
    float m_nearForce;    // 1408: property "sbcs"
    float m_farForce;     // 1412: property "sbes"
    float m_force;        // 1416: property "sbfr"
    float m_activeForce;  // 1420: negative to suck
    float m_coneAngle;    // 1424: property "sbdg"
};

// A reference to an actor that is linked when it is made
class CLinkedActorRef : public ActorRef {
public:
    CLinkedActorRef(CActor* actor) __asm__("__ct__17safe_ptr_6CActor_FP6CActor");
    ~CLinkedActorRef() __asm__("_._t8safe_ptr1Z6CActor");
    CActor& operator*() const __asm__("__ml__17safe_ptrCFv");
};

// The angle between the view of an actor and the direction from it to the player. Measures it when it is asked for the first time.
class CAngleBetween {
public:
    CAngleBetween() : m_actor(0), m_angle(-1.0f) {}
    float ComputeAngleBetween() const;
    void Forget() { m_angle = -1.0f; }
    float Angle() const { return m_angle < 0.0f ? ComputeAngleBetween() : m_angle; }

    CLinkedActorRef m_actor;
    float m_angle;  // 12: negative until it is computed
};

// Holds on to the player with lightning, and backs away from it.
class CHobbleTrod : public CCreature {
public:
    CHobbleTrod(const char* name, const char* className, const char* geometryFileName);
    virtual inline ~CHobbleTrod();
    virtual void Update(float time);
    virtual void AdvanceIdleMode(float time);
    virtual void AdvanceEvadeMode(float time);
    virtual void AdvanceApproachMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void DetectAndTargetPlayer();
    virtual int HandleMessage(CActor* from, int message, const void* first, const void* second);
    virtual void HandleDeath();
    virtual void EnterIdleMode();
    virtual void EnterEvadeMode();
    virtual void EnterApproachMode();
    virtual void ExitStunFarMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    int CheckForBackToCliff() const;
    void BreakHoldOnPlayer();

    CLinkedActorRef m_lightning;  // 1400: holds the two together
    float m_holdTime;             // 1412: negative when it does not count
    int m_isAtCliff;              // 1416: nothing is behind it to stand on
    int m_waits;                  // 1420
};

class CPuggle : public CCreature {
public:
    CPuggle(const char* name, const char* className, const char* geometryFileName);
    virtual ~CPuggle();
    virtual void AdvanceAttackMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int BounceAndDamagePlayerOnCollision() const;

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterCharge(CActor& actor);
    static void AdvanceCharge(CActor& actor, float time);
    static void ExitCharge(CActor& actor);
    static void EnterMissed(CActor& actor);
    static void AdvanceMissed(CActor& actor, float time);
    static void ExitMissed(CActor& actor);

    void EnterChargeMode();
    void AdvanceChargeMode(float time);
    void AdvanceMissedMode(float time);
    void EnterMissedMode();
};

class CKrunk : public CCreature {
public:
    CKrunk(const char* name, const char* className, const char* geometryFileName);
    virtual ~CKrunk();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int EnterAlertOrNextBestMode();
    virtual int EnterApproachOrNextBestMode();
    virtual int EnterRecoverOrNextBestMode();
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void DetectAndTargetPlayer();
    virtual void EnterAlertMode();
    virtual void AdvanceAlertMode(float time);
    virtual void ExitAlertMode();
    virtual void AdvanceApproachMode(float time);
    virtual void EnterAttackMode();
    virtual void AdvanceAttackMode(float time);
    virtual void ExitAttackMode();
    virtual void AdvanceRecoverMode(float time);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

// Walks faster and faster to the player.
class CHulk : public CCreature {
public:
    CHulk(const char* name, const char* className, const char* geometryFileName);
    virtual ~CHulk();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual int EnterApproachOrNextBestMode();
    virtual int TargetIsWithinAttackRange(float factor) const;
    virtual int ChooseEvadeAnimationOverlay();
    virtual void EnterApproachMode();
    virtual void AdvanceApproachMode(float time);
    virtual void ExitApproachMode();
    virtual void AdvanceStunnedMode(float time);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    float m_walkSpeed;  // 1400
};


class CModdax : public CCreature {
public:
    CModdax(const char* name, const char* className, const char* geometryFileName);
    virtual ~CModdax();
    virtual void AdvanceAttackMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual int MovesTowardsTargetDuringAttack() const;

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

class CPodling : public CCreature {
public:
    CPodling(const char* name, const char* className, const char* geometryFileName);
    virtual ~CPodling();
    virtual int TargetIsWithinAttackRange(float factor) const;
    virtual void AdvanceApproachMode(float time);
    virtual int EnterRecoverOrNextBestMode();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int ChooseFlankAnimationOverlay();
    virtual int ChooseEvadeAnimationOverlay();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual int BounceAndDamagePlayerOnCollision() const;

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterStunRecover(CActor& actor);
    static void AdvanceStunRecover(CActor& actor, float time);
    static void ExitStunRecover(CActor& actor);

    void EnterStunRecoverMode();
    void AdvanceStunRecoverMode(float time);
    void ExitStunRecoverMode();
};

class CFlemblossom1 : public CCreature {
public:
    CFlemblossom1(const char* name, const char* className, const char* geometryFileName);
    virtual ~CFlemblossom1();
    virtual void HandleSpawnedActor(CActor& projectile);
    virtual int EnterAttackOrNextBestMode();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Update(float time);
    virtual void AdvanceAttackMode(float time);
    virtual void EnterDieMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

// Attacks when it faces the player well enough.
class CFlemblossom2 : public CCreature {
public:
    CFlemblossom2(const char* name, const char* className, const char* geometryFileName);
    virtual ~CFlemblossom2();
    virtual void Update(float time);
    virtual void HandleSpawnedActor(CActor& projectile);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int DoAttack();
    virtual void AdvanceAttackMode(float time);
    virtual int EnterAlertOrNextBestMode();
    virtual int EnterAttackOrNextBestMode();
    virtual void EnterDieMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    float m_maximumAngle;  // 1400: property "cfb2yaw"
    int m_canAttackNow;    // 1404
};

// Flies along a curve and leans into it.
// Joins another one of its kind; the two attack the player together.
class CBlastBug : public CCreature {
public:
    CBlastBug(const char* name, const char* className, const char* geometryFileName);
    virtual ~CBlastBug();
    virtual void Update(float time);
    virtual void DetectAndTargetPlayer();
    virtual void AdvanceApproachMode(float time);
    virtual void EnterFlankMode();
    virtual void AdvanceAttackMode(float time);
    virtual void Setup();
    virtual void HandleChangeInUpdateStatus(int isUpdated);
    virtual void End();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int IsOutsideLeashRange() const;
    virtual void HandleEndOfAnimationOverlay();
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual int ShouldIgnoreObstacleHandling() const;
    virtual int EnterFlankOrNextBestMode();
    virtual int EnterAttackOrNextBestMode();
    virtual void AdvanceFlankMode(float time);
    virtual void EnterDieMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    void AttemptToFormCircuit();
    int LightningCollidedWithPlayer() const;
    void BreakFromBuddy();

    CAngleBetween m_view;       // 1400
    CLinkedActorRef m_partner;    // 1416
    CLinkedActorRef m_lightning;  // 1428: between the two
    int m_chargeAnimation;      // 1440
    float m_chargeTime;         // 1444: negative when it does not count
    int m_leads;                // 1448: this one started the pair
};

class CFlopper : public CCreature {
public:
    CFlopper(const char* name, const char* className, const char* geometryFileName);
    virtual ~CFlopper();
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void AdvanceAttackMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual int ShouldIgnoreObstacleHandling() const;
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual int SetMode(int mode);
    virtual void TurnOnCollisionWithPlayer();
    virtual void TurnOffCollisionWithPlayer(float time);
    virtual int EnterPatrolOrNextBestMode();
    virtual void ExitAttackMode();
    virtual void EnterStunHighMode();
    virtual void ExitStunHighMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterDive(CActor& actor);
    static void AdvanceDive(CActor& actor, float time);
    static void ExitDive(CActor& actor);
    static void EnterBump(CActor& actor);
    static void AdvanceBump(CActor& actor, float time);
    static void ExitBump(CActor& actor);
    static void EnterLookAround(CActor& actor);
    static void AdvanceLookAround(CActor& actor, float time);
    static void ExitLookAround(CActor& actor);
    static void EnterJump(CActor& actor);
    static void AdvanceJump(CActor& actor, float time);
    static void ExitJump(CActor& actor);
    static void EnterHoldPosition(CActor& actor);
    static void AdvanceHoldPosition(CActor& actor, float time);
    static void ExitHoldPosition(CActor& actor);

    void EnterDiveMode();
    void AdvanceDiveMode(float time);
    void ExitDiveMode();
    void AdvanceJumpMode(float time);
    void AdvanceHoldPositionMode(float time);
    void EnterBumpMode();
    void AdvanceBumpMode(float time);
    void ExitBumpMode();
    void EnterLookAroundMode();
    void AdvanceLookAroundMode(float time);
    void ExitLookAroundMode();
    void EnterJumpMode();
    void ExitJumpMode();
    void EnterHoldPositionMode();
    void ExitHoldPositionMode();

    vector3 m_lastVelocity;  // 1400
    vector3 m_velocity;      // 1412
};

class CFlymbee : public CCreature {
public:
    CFlymbee(const char* name, const char* className, const char* geometryFileName);
    virtual ~CFlymbee();
    virtual void AdvanceApproachMode(float time);
    virtual void AdvanceAttackMode(float time);
    virtual void AdvanceFlankMode(float time);
    virtual void AdvanceEvadeMode(float time);
    virtual int ChooseApproachAnimationOverlay();
    virtual int ChooseFlankAnimationOverlay();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int EnterFlankOrNextBestMode();
    virtual int EnterApproachOrNextBestMode();
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual int MovesTowardsTargetDuringAttack() const;
    virtual int SetMode(int mode);
    virtual void EnterApproachMode();
    virtual void ExitApproachMode();
    virtual void ExitFlankMode();
    virtual void ExitEvadeMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    int m_charges;         // 1400: one after the other
    float m_approachTime;  // 1404: negative when it does not count
    int m_isStopped;       // 1408
    int m_chargesAgain;    // 1412
};

// Takes the player to its drop point.
class CFlink : public CCreature {
public:
    CFlink(const char* name, const char* className, const char* geometryFileName);
    virtual ~CFlink();
    virtual void DetectAndTargetPlayer();
    virtual void EnterAttackMode();
    virtual void AdvanceAttackMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int ChooseApproachAnimationOverlay();
    virtual int HandleMessage(CActor* from, int message, const void* first, const void* second);
    virtual int DetectPlayer();
    virtual float MovingSpeed() const;

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    void ReleasePlayer();

    vector3 m_offset;   // 1400: from the Flink to the player
    vector3 m_start;    // 1412
    float m_liftTime;   // 1424: negative when it does not count
    float m_speed;      // 1428
};

class CBoulderDasher : public CCreature {
public:
    CBoulderDasher(const char* name, const char* className, const char* geometryFileName);
    virtual ~CBoulderDasher();
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void AdvanceApproachMode(float time);
    virtual void EnterAttackMode();
    virtual void AdvanceAttackMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual void Update(float time);
    virtual void DetectAndTargetPlayer();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual int ShouldIgnoreObstacleHandling() const;
    virtual void HandleBeingHurt();
    virtual void AdvanceIdleMode(float time);
    virtual int EnterApproachOrNextBestMode();
    virtual int EnterAttackOrNextBestMode();
    virtual void EnterApproachMode();
    virtual void ExitAttackMode();
    virtual void EnterStunnedMode();
    virtual void AdvanceStunnedMode(float time);
    virtual void EnterRecoverMode();
    virtual void AdvanceRecoverMode(float time);
    virtual void ExitRecoverMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterPrepareToJump(CActor& actor);
    static void AdvancePrepareToJump(CActor& actor, float time);
    static void ExitPrepareToJump(CActor& actor);
    static void EnterHitGround(CActor& actor);
    static void AdvanceHitGround(CActor& actor, float time);
    static void ExitHitGround(CActor& actor);
    static void EnterUncurl(CActor& actor);
    static void AdvanceUncurl(CActor& actor, float time);
    static void ExitUncurl(CActor& actor);

    void EnterPrepareToJumpMode();
    void AdvancePrepareToJumpMode(float time);
    void ExitPrepareToJumpMode();
    void EnterHitGroundMode();
    void AdvanceHitGroundMode(float time);
    void ExitHitGroundMode();
    void AdvanceUncurlMode(float time);
};

class CGhost : public CCreature {
public:
    CGhost(const char* name, const char* className, const char* geometryFileName);
    virtual ~CGhost() = 0;
    virtual void AdvancePatrolMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual void Update(float time);
    virtual void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void HandleBeingHurt();
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual void DetectAndTargetPlayer();
    virtual void TurnOnCollisionWithPlayer();
    virtual void TurnOffCollisionWithPlayer(float time);
    virtual void EnterAlertMode();
    virtual void AdvanceAlertMode(float time);
    virtual void ExitAttackMode();
    virtual void EnterDieMode();
    virtual void AdvanceDieMode(float time);

    // The slots after those of CCreature
    virtual void EnterFadeAwayMode();        // 212
    virtual void AdvanceFadeAwayMode(float time);        // 213
    virtual void ExitFadeAwayMode();        // 214

    // The functions of the mode table
    static void EnterFadeAway(CActor& actor);
    static void AdvanceFadeAway(CActor& actor, float time);
    static void ExitFadeAway(CActor& actor);

    int m_wasHit;  // 1400: while it was visible
};

class CWhisper : public CGhost {
public:
    CWhisper(const char* name, const char* className, const char* geometryFileName);
    virtual ~CWhisper();
    virtual void EnterAttackMode();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Update(float time);
    virtual int DoAttack();
    virtual void AdvanceAttackMode(float time);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

// Jumps to a point behind the player.
class CSnicker : public CGhost {
public:
    CSnicker(const char* name, const char* className, const char* geometryFileName);
    virtual ~CSnicker();
    virtual void Update(float time);
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual void AdvanceAttackMode(float time);
    virtual void ExitFadeAwayMode();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual int DoAttack();
    virtual void EnterAttackMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterSwoopAttack(CActor& actor);
    static void AdvanceSwoopAttack(CActor& actor, float time);
    static void ExitSwoopAttack(CActor& actor);

    void EnterSwoopAttackMode();
    void AdvanceSwoopAttackMode(float time);
    void ExitSwoopAttackMode();

    int m_isLunging;  // 1408
};

class CTikTok : public CCreature {
public:
    CTikTok(const char* name, const char* className, const char* geometryFileName);
    virtual ~CTikTok();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int EnterAlertOrNextBestMode();
    virtual int EnterApproachOrNextBestMode();
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void HandleBeingHurt();
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual int IgnoresTargetOutsideLeashRange(const CActor& target) const;
    virtual void ExitAttackMode();
    virtual void EnterRecoverMode();
    virtual void ExitRecoverMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterIgnite(CActor& actor);
    static void AdvanceIgnite(CActor& actor, float time);
    static void ExitIgnite(CActor& actor);

    void EnterIgniteMode();
    void AdvanceIgniteMode(float time);
    void ExitIgniteMode();
};

// The limits and the present angles of a head. INFERRED: the names
struct CLookAngles {
    float m_pitch, m_yaw, m_roll;
    CLookAngles() {}
    CLookAngles(float pitch, float yaw, float roll) : m_pitch(pitch), m_yaw(yaw), m_roll(roll) {}
    void Set(float pitch, float yaw, float roll) { m_pitch = pitch; m_yaw = yaw; m_roll = roll; }
};
struct CLook {
    CLookAngles m_lowest, m_highest, m_current;
};

// Guards a room, walks from node to node of the navigation graph, and hunts the player.
class CRex : public CBossCreature {
public:
    // Runs out after a time picked at random around a base value
    struct WaitTimer {
        void Clear() {
            m_base = -1.0f;
            m_variation = -1.0f;
            m_limit = -1.0f;
            m_elapsed = -1.0f;
        }
        void Restart() {
            m_limit = m_base + x_frand__Fff(-m_variation, m_variation);
            m_limit = maxFloat(m_limit, 0.0f);
            m_elapsed = 0.0f;
        }
        void Advance(float time) { m_elapsed += time; }
        bool IsOver() const { return m_elapsed > m_limit; }

        float m_base;
        float m_variation;
        float m_limit;
        float m_elapsed;
    };
    struct Interest {  // CInterestManager
        ~Interest() __asm__("_._16CInterestManager");

        int unknown0[23];
    };

    CRex(const char* name, const char* className, const char* geometryFileName);
    virtual ~CRex();
    virtual void Update(float time);
    virtual void HandleHey(CActor&, CActor*, const char* message, float);
    virtual void AdvanceAttackMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void HandleAllResourcesLoaded(CGeometry* geometry);
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void HandleDamage(CDamageInfo& damage, int option);
    virtual void HandleBeingHurt();
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual void EnterReturnMode();
    virtual void AdvanceStunnedMode(float time);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterRun(CActor& actor);
    static void AdvanceRun(CActor& actor, float time);
    static void ExitRun(CActor& actor);
    static void EnterJump(CActor& actor);
    static void AdvanceJump(CActor& actor, float time);
    static void ExitJump(CActor& actor);
    static void EnterBark(CActor& actor);
    static void AdvanceBark(CActor& actor, float time);
    static void ExitBark(CActor& actor);
    static void EnterGrowl(CActor& actor);
    static void AdvanceGrowl(CActor& actor, float time);
    static void ExitGrowl(CActor& actor);

    static const matrix4* HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor);
    void TurnToGrowl(float time);
    void ApproachPlayer(float time);
    void JumpAtPlayer(float time);
    void Navigate();
    void Patrol();
    void ChasePlayer(float time);
    void TurnTowardsPos(float x, float z);
    void GuardRoom(float time);

    float unknown1408;       // 1408: property "kr"
    float m_messageTime;     // 1412: negative when it does not count
    matrix4 m_headMatrix;    // 1416
    vector3 m_mouth;         // 1480
    CLook m_look;            // 1492
    Interest m_interest;     // 1528
    CNavData* m_nav;         // 1620
    int m_nextNode;          // 1624
    int m_lastNode;          // 1628
    int m_playerNode;        // 1632: -1 when not known
    int m_ownNode;           // 1636: -1 when not known
    int m_path[4];           // 1640
    WaitTimer m_barkTimer;   // 1656
    WaitTimer m_jumpTimer;   // 1672
    unsigned char m_isChasing;       // 1688
    unsigned char m_canJump;         // 1689
    unsigned char m_mustChase;       // 1690
    unsigned char m_mustJump;        // 1691
    unsigned char m_playerIsInRoom;  // 1692: INFERRED
    unsigned char m_waitsForPlayer;  // 1693
    unsigned char m_mustGrowl;       // 1694
    unsigned char m_isAsleep;        // 1695
    unsigned char m_isForced;        // 1696
    unsigned char m_isHeld;          // 1697
    unsigned char m_isOnFloor;       // 1698
    unsigned char m_hasGrowled;      // 1699
};

// Jumps on the player along a curve and leans into it.
class CBaseShadowWraith : public CCreature {
public:
    CBaseShadowWraith(const char* name, const char* className, const char* geometryFileName);
    virtual ~CBaseShadowWraith();
    virtual void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);
    virtual void EnterAttackMode();
    virtual void AdvanceAttackMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void TargetPlayer(CActor*);
    virtual int EnterAttackOrNextBestMode();
    virtual void ExitAttackMode();

    // The slot after those of CCreature
    virtual void HandleSuccessfulAttack() = 0;  // 212

    int AttemptToAttackActor(CActor* actor);

    vector3 m_lastVelocity;  // 1400
    vector3 m_velocity;      // 1412
    CActor* m_prey;          // 1424
    int m_climbs;            // 1428: jumps to its own height when the player is much higher or lower
};

class CShadowWraith : public CBaseShadowWraith {
public:
    CShadowWraith(const char* name, const char* className, const char* geometryFileName);
    virtual ~CShadowWraith();
    virtual void Update(float time);
    virtual void AdvanceApproachMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void HandleSuccessfulAttack();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void HandleBeingHurt();
    virtual void TargetPlayer(CActor* player);
    virtual int EnterAttackOrNextBestMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

// Sinks into the ground and hides when the player looks at it.
class CShadowCreep : public CBaseShadowWraith {
public:
    CShadowCreep(const char* name, const char* className, const char* geometryFileName);
    virtual ~CShadowCreep();
    virtual int DoRecover();
    virtual void AdvanceIdleMode(float time);
    virtual int EnterApproachOrNextBestMode();
    virtual void AdvanceApproachMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Update(float time);
    virtual int TurnTowardsTarget(float time);
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void TurnOnCollisionWithPlayer();
    virtual void TurnOffCollisionWithPlayer(float time);
    virtual int ShouldIgnoreObstacleHandling() const;
    virtual void AdvanceRecoverMode(float time);
    virtual void HandleSuccessfulAttack();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterSink(CActor& actor);
    static void AdvanceSink(CActor& actor, float time);
    static void ExitSink(CActor& actor);
    static void EnterIdleSink(CActor& actor);
    static void AdvanceIdleSink(CActor& actor, float time);
    static void ExitIdleSink(CActor& actor);
    static void EnterHide(CActor& actor);
    static void AdvanceHide(CActor& actor, float time);
    static void ExitHide(CActor& actor);
    static void EnterRise1(CActor& actor);
    static void AdvanceRise1(CActor& actor, float time);
    static void ExitRise1(CActor& actor);
    static void EnterRise2(CActor& actor);
    static void AdvanceRise2(CActor& actor, float time);
    static void ExitRise2(CActor& actor);

    void AdvanceHideMode(float time);
    int PlayerHasBackTurned() const;
    void EnterSinkMode();
    void AdvanceSinkMode(float time);
    void ExitSinkMode();
    void EnterIdleSinkMode();
    void AdvanceIdleSinkMode(float time);
    void ExitIdleSinkMode();
    void EnterHideMode();
    void ExitHideMode();
    int ShouldHide() const;
    int ShouldApproachPlayer();
    void EnterRise1Mode();
    void AdvanceRise1Mode(float time);
    void ExitRise1Mode();
    void EnterRise2Mode();
    void AdvanceRise2Mode(float time);
    void ExitRise2Mode();

    int m_canTurn;  // 1432
};

class CShadowMinion : public CCreature {
public:
    CShadowMinion(const char* name, const char* className, const char* geometryFileName);
    virtual inline ~CShadowMinion();
    virtual void Begin();
    virtual void Update(float time);
    virtual int TargetIsWithinAttackRange(float factor) const;
    virtual int DoAttack();
    virtual void EnterEvadeMode();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void End();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual void HandleBeingHurt();
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual int ShouldIgnoreObstacleHandling() const;
    virtual int EnterRecoverOrNextBestMode();
    virtual int DoIdle();
    virtual void AdvanceIdleMode(float time);
    virtual void EnterApproachMode();
    virtual void AdvanceEvadeMode(float time);
    virtual void ExitEvadeMode();
    virtual int EnterAttackOrNextBestMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterIdleLook(CActor& actor);
    static void AdvanceIdleLook(CActor& actor, float time);
    static void ExitIdleLook(CActor& actor);
    static void EnterSwingLow(CActor& actor);
    static void AdvanceSwingLow(CActor& actor, float time);
    static void ExitSwingLow(CActor& actor);
    static void EnterSwingHigh(CActor& actor);
    static void AdvanceSwingHigh(CActor& actor, float time);
    static void ExitSwingHigh(CActor& actor);
    static void EnterThrow(CActor& actor);
    static void AdvanceThrow(CActor& actor, float time);
    static void ExitThrow(CActor& actor);
    static void EnterIdleAttack(CActor& actor);
    static void AdvanceIdleAttack(CActor& actor, float time);
    static void ExitIdleAttack(CActor& actor);

    void EnterIdleLookMode();
    void AdvanceIdleLookMode(float time);
    void ExitIdleLookMode();
    void EnterSwingLowMode();
    void AdvanceSwingLowMode(float time);
    void ExitSwingLowMode();
    void EnterSwingHighMode();
    void AdvanceSwingHighMode(float time);
    void ExitSwingHighMode();
    void EnterThrowMode();
    void AdvanceThrowMode(float time);
    void ExitThrowMode();
    void EnableWeaponPlayerCollision();
    void DisableWeaponPlayerCollision();
    void EnterIdleAttackMode();
    void AdvanceIdleAttackMode(float time);
    void ExitIdleAttackMode();

    float m_throwAlertTime;  // 1400: property "tad". INFERRED: the name
};

class CShark : public CCreature {
public:
    CShark(const char* name, const char* className, const char* geometryFileName);
    virtual ~CShark();
    virtual void EnterRecoverMode();
    virtual void AdvancePatrolMode(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void HandleAllResourcesLoaded(CGeometry* geometry);
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void TurnOnCollisionWithPlayer();
    virtual void TurnOffCollisionWithPlayer(float time);
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);
    virtual int EnterRecoverOrNextBestMode();
    virtual void AdvanceRecoverMode(float time);
    virtual void AdvanceDieMode(float time);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    static const matrix4* HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor);

    matrix4 m_headMatrix;  // 1400
    CLook m_look;          // 1464
};

class CBaseGooBeast : public CCreature {
public:
    CBaseGooBeast(const char* name, const char* className, const char* geometryFileName);
    virtual ~CBaseGooBeast();
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual void Update(float time);
    virtual void HandleAllResourcesLoaded(CGeometry* geometry);
    virtual void AdvanceDieMode(float time);

    static const matrix4* HeadTrackCallBack(const matrix4* m1, const matrix4* m2, const vector3& unused, int bone, void* actor);

    CLook m_look;          // 1400
    int unknown1436;
    matrix4 m_headMatrix;  // 1440
    int m_spawnId;         // 1504: -1 and -2 for one that came out of another
};

class CGooBeast : public CBaseGooBeast {
public:
    CGooBeast(const char* name, const char* className, const char* geometryFileName);
    virtual ~CGooBeast();
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Update(float time);
    virtual void CopyStateFrom(const CCreature& other);

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
};

// Comes out of a dead CGooBeast.
class CMiniGooBeast : public CBaseGooBeast {
public:
    CMiniGooBeast(const char* name, const char* className, const char* geometryFileName);
    virtual ~CMiniGooBeast();
    virtual void Update(float time);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual void Setup();
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void HandleCollisionWithPlayer(CActor&, const CCollision& collision);
    virtual void HandleSpawnedActor(CActor& spawned);
    virtual void EnterDieMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    float m_lifeTime;  // 1512: property "mgbrt"
};

class CYabuGuard : public CCreature {
public:
    CYabuGuard(const char* name, const char* className, const char* geometryFileName);
    virtual inline ~CYabuGuard();
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual void HandleDamage(CDamageInfo& damage, int option);
    virtual const CActorModeInfo* ModeTable() const;
    virtual const CActorModeInfoList* ModeHierarchy() const;
    virtual int BounceAndDamagePlayerOnCollision() const;
    virtual int EnterRecoverOrNextBestMode();
    virtual int EnterRetreatOrNextBestMode();
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);
    virtual void DetectPlayerAttack();
    virtual int DoAttack();
    virtual int TargetIsWithinAttackRange(float factor) const;
    virtual int MovesTowardsTargetDuringAttack() const;
    virtual int ChooseFlankAnimationOverlay();
    virtual int ShouldIgnoreObstacleHandling() const;
    virtual int IsAbleToLeaveStunModeToEnter(int mode) const;
    virtual void AdvanceIdleMode(float time);
    virtual void EnterEvadeMode();
    virtual void AdvanceEvadeMode(float time);
    virtual void AdvanceFlankMode(float time);
    virtual void AdvanceStunnedMode(float time);
    virtual void EnterRecoverMode();
    virtual void AdvanceRecoverMode(float time);
    virtual void ExitRecoverMode();

    static CActor* Make(const char* name, const char* className, const char* geometryFileName);

    // The functions of the mode table
    static void EnterSwingAxe(CActor& actor);
    static void AdvanceSwingAxe(CActor& actor, float time);
    static void ExitSwingAxe(CActor& actor);
    static void EnterPullAxe(CActor& actor);
    static void AdvancePullAxe(CActor& actor, float time);
    static void ExitPullAxe(CActor& actor);

    void EnterSwingAxeMode();
    void AdvanceSwingAxeMode(float time);
    void ExitSwingAxeMode();
    void EnterPullAxeMode();
    void AdvancePullAxeMode(float time);
    void ExitPullAxeMode();

    float m_swingTime;         // 1400: property "gxwt"
    float m_swingElapsed;      // 1404
    float m_swingProbability;  // 1408: property "csp"
};

// Tests and small functions that the enemies share. INFERRED: all names in this part. The compiled code tells the spellings apart: a
// test that returns bool is not the same as one that returns int.
inline bool HasNoMode(const CActor* actor) { return actor->m_mode.Get() == 0; }
inline int Mode(const CActor* actor) { return HasNoMode(actor) ? 0 : actor->m_mode->m_current; }
inline int LacksMode(const CActor* actor) { return actor->m_mode.Get() == 0; }
inline int ModeNumber(const CActor* actor) { return LacksMode(actor) ? 0 : actor->m_mode->m_current; }
inline float ModeAge(const CActor* actor) { return LacksMode(actor) ? 0.0f : actor->m_mode->m_time; }

inline const vector3& PositionOf(const CActor* actor) { return actor->m_position; }
inline float HitStunLeft(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_hitStunLeft : 0.0f; }
inline bool IsDead(const CActor* actor) {
    bool isDead = false;
    if (!actor->m_health.Get() || actor->m_health->m_health <= 0.0f) isDead = true;
    return isDead;
}
inline float HealthOf(const CActor* actor) { return actor->m_health.Get() ? actor->m_health->m_health : 0.0f; }
inline bool IsAttackable(const CActor* actor) { return (actor->m_settings & 0x40000) != 0; }

inline bool IsHeld(const CActor* actor) {
    bool isHeld = false;
    if (actor->m_joystick && actor->JoystickIsActive()) isHeld = true;
    return isHeld;
}
// A bit of the property "cf". INFERRED: the name
inline bool MovesOnlyWhenSet(const CCreature* creature) {
    bool isSet = true;
    if (!(creature->m_creatureSettings & 0x40)) isSet = false;
    return isSet;
}

inline const vector3& Velocity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_velocity : CActor::m_ZeroVector; }
inline float Gravity(const CActor* actor) { return actor->m_physics ? actor->m_physics->m_gravity : 0.0f; }
inline void SetVelocity(CActor* actor, const vector3& velocity) {
    if (!actor->m_physics) actor->AddPhysics();
    actor->m_physics->m_velocity = velocity;
}
inline ActorList& ChasersOf(CLevel* level) { return static_cast<CJinxedLevel*>(level)->m_chasers; }
inline ActorList& TargetsOf(CLevel* level) { return static_cast<CJinxedLevel*>(level)->m_targets; }
inline float GravityOf(const CLevel* level) { return level->m_properties.m_gravity.y; }

inline bool HasNoSpecialties(const CActor* actor) { return actor->m_specialties.Get() == 0; }
inline CTouchedGround* Touched(const CActor* actor) {
    return HasNoSpecialties(actor) ? 0 : static_cast<CTouchedGround*>(actor->m_specialties->m_groundInfo);
}

inline int HasShadow(const CActor* actor) {
    return actor->m_specialties.Get() ? reinterpret_cast<int>(actor->m_specialties->m_shadow) : 0;
}

inline float Absolute(float value) { return value < 0.0f ? -value : value; }
inline float Square(float value) { return value * value; }
inline void SubtractFlat(vector3& v, const vector3& other) {
    v.x -= other.x;
    v.z -= other.z;
    v.y = 0.0f;
}
inline float DistanceSquared(const vector3& a, const vector3& b) {
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    vector3 way;
    way.x = x;
    way.y = y;
    way.z = z;
    return x * x + y * y + z * z;
}
inline float DistanceSquared(const CActor* a, const CActor* b) { return DistanceSquared(PositionOf(a), PositionOf(b)); }
inline float FlatDistanceSquared(const vector3& a, const vector3& b) {
    float x = a.x - b.x, z = a.z - b.z;
    return x * x + z * z;
}
inline float FlatDistanceSquared(const CActor* a, const CActor* b) {
    float x = a->m_position.x - b->m_position.x, z = a->m_position.z - b->m_position.z;
    return x * x + z * z;
}
inline float FlatDistanceSquaredToPoint(const CCreature* creature, const vector3& point) {
    float x = creature->Position().x - point.x, z = creature->Position().z - point.z;
    return x * x + z * z;
}
inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline vector3 Plus(const vector3& a, const vector3& b) { return vector3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline vector3 Times(const vector3& a, float s) { return vector3(a.x * s, a.y * s, a.z * s); }

// Makes the direction one unit long in the X-Z plane; false when it is too short.
inline bool NormalizeOnly(vector3& v) {
    float lengthSquared = v.x * v.x + v.z * v.z;
    bool valid = lengthSquared >= 1e-25f;
    if (valid) {
        float scale = x_1oversqrt__Ff(lengthSquared);
        v.x *= scale;
        v.z *= scale;
    }
    return valid;
}
inline bool NormalizeFlat(vector3& v) {
    v.y = 0.0f;
    return NormalizeOnly(v);
}
#ifndef GAME_PAIRED_MATRIX_HPP  // it has the same function
// Makes the direction one unit long. Scales a very short one up before the second try.
inline int Normalize(vector3& v) {
    float square = v.LengthSquared();
    float scale;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v *= scale;
        return 1;
    }
    float x = v.x * 1e6f, y = v.y * 1e6f, z = v.z * 1e6f;
    square = x * x + y * y + z * z;
    if (square >= 1e-7f) {
        scale = x_1oversqrt__Ff(square);
        v.Set(x * scale, y * scale, z * scale);
        return 1;
    }
    return 0;
}
#endif
inline float AngleBetween(const vector3& a, const vector3& b) {
    float lengths = a.Length() * b.Length();
    if (lengths == 0.0f) return 0.0f;
    float cosine = Dot(a, b) / lengths;
    if (cosine > 1.0f)
        cosine = 1.0f;
    else if (cosine < -1.0f)
        cosine = -1.0f;
    return x_acos__Ff(cosine);
}
inline float Heading(const vector3& direction) { return x_atan2__Fff(direction.x, direction.z); }
// Up and down angle of a direction
inline float Pitch(const vector3& v) {
    float flat = x_sqrt__Ff(v.x * v.x + v.z * v.z);
    return -x_atan2__Fff(v.y, flat);
}
// Goes to the target by one step at most.
inline float StepTowards(float value, const float& target, float step) {
    float difference = target - value;
    if (difference < -step) return value - step;
    return difference > step ? value + step : target;
}
inline float Clamp(float value, float low, float high) { return value <= low ? low : value >= high ? high : value; }

// The angles for changes; the matrices must be made again.
inline radian3& ChangeAngles(CActor* actor) {
    actor->m_oldParts |= CActor::kRotated;
    return actor->m_rotation.EditAngles();
}

inline char TryMode(CCreature* creature, int mode) { return creature->SetMode(mode) != 0; }
// INFERRED: that the result goes through a variable. Retail shares the end of these calls, which it never does for a plain call.
inline bool ChangeMode(CCreature* creature, int mode) {
    bool changed = TryMode(creature, mode);
    return changed;
}

// The same for functions that return the result
inline int EnterMode(CCreature* creature, int mode) {
    int entered = creature->SetMode(mode);
    if (!entered) return 0;
    return entered;
}

// Both targets go to one point.
inline void AimAt(CCreature* creature, const vector3& point) {
    creature->m_moveTarget.Set(point);
    creature->m_turnTarget.Set(point);
}
// A point on the line from the creature to the player, beyond the player, at the player's height.
inline void AimBeyondPlayer(CCreature* creature, float factor) {
    CCreature* player = Player(creature);
    vector3 toPlayer = player->m_position;
    toPlayer -= creature->Position();
    vector3 point(toPlayer.x * factor + player->Position().x, player->Position().y, toPlayer.z * factor + player->Position().z);
    creature->m_turnTarget.Set(point);
    creature->m_moveTarget.Set(point);
}

// Is there a player, at a height that this creature can reach?
inline bool FliesFree(const CActor* actor) {
    bool flies = true;
    if (!(actor->m_settings & 0x80000)) flies = false;
    return flies;
}
inline bool HasReachablePlayer(const CActor* actor) {
    if (!Player__6CLevelCFi(actor->m_level, 0)) return false;
    if (!FliesFree(actor)) {
        const float reach = 20.0f;
        if (Absolute(Player__6CLevelCFi(actor->m_level, 0)->m_position.y - actor->m_position.y) > reach) return false;
    }
    return true;
}

extern "C" {
extern const CProperty m_MemberProperties__9CCreature[], lbl_802831B8[], m_MemberProperties__Q29CCreature14CCreatureLeash[], m_MemberProperties__Q29CCreature8CTimings[];
}
// The property tables of CCreature. Three of them count from the first field of a group.
inline bool ParsePropertyGroup(CTextFileParser& parser, void* group, const CProperty* properties) {
    bool parsed = false;
    if (parser.GetProperty(group, properties)) parsed = true;
    return parsed;
}
inline bool ParseCreatureProperty(CCreature* creature, CTextFileParser& parser) {
    return parser.GetProperty(creature, m_MemberProperties__9CCreature)
        || ParsePropertyGroup(parser, &creature->m_viewAngle, lbl_802831B8)
        || ParsePropertyGroup(parser, &creature->m_leash, m_MemberProperties__Q29CCreature14CCreatureLeash)
        || ParsePropertyGroup(parser, &creature->m_times, m_MemberProperties__Q29CCreature8CTimings)
        || creature->CActor::ParseProperty(parser);
}

#endif
