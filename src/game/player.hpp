#ifndef GAME_PLAYER_HPP
#define GAME_PLAYER_HPP

// CPlayerObject: the player.
//
// Evidence. Method names and parameters: the symbols of the PS2 build. Virtual functions: the method table of the retail game
// (0x802B4220); the number is the slot. CPlayerParameters: the property table of ParseProperty (0x8027B5E0), which has the names of the
// developers and the offsets. The other members: the functions named behind them, or what several functions do with them. A member
// unknownN (N is its byte offset) has no evidence for a name yet, or the earlier versions in the sources did not agree about it.
#include "game/actor.hpp"

class CCreature;
class CWallClimber;
class CPlayerObject;

// One attack of the player. INFERRED: the member names.
class CPlayerAttack {
public:
    enum PlayerAttackType { kDefaultAttack };

    void ApplyPlayerAttack(const vector3& position, CPlayerObject& player, int index) const;
    void ApplyPlayerAttack(CActor& actor, const vector3& hit, int part, CPlayerObject& player) const;
    void ApplyCreatureAttack(const vector3& position, CActor* creature, CPlayerObject& player) const;
    void BounceVictimBack(CActor& victim, CActor* attacker, const vector3& from) const;
    void BouncePlayerBack(CPlayerObject& player, const vector3& from) const;

    float m_damage;          // 0
    float m_radius;          // 4
    float m_obstacleRadius;  // 8
    float m_push;            // 12
    float m_lift;            // 16
    int m_direction;         // 20
    int unknown24[2];
    PlayerAttackType m_type; // 32
    int unknown36;
    int m_usesPoint;         // 40
    vector3 m_point;         // 44
    float m_time;            // 56
};
// What the player does in one mode. INFERRED: the member names, from GetModeData and SetModeData.
struct PlayerModeDataStruct {
    int m_mode;        // 0
    float m_gravity;   // 4
    float m_friction;  // 8
    float unknown12;
    const float* m_speed;  // 16: CurrentRateOfDeceleration
};
enum eMascotAIMode { kNoMode };
enum ePlayerCurrentlyMovingHand { kNoHand };

// Set in the level files. The angles are in degrees.
struct CPlayerParameters {
    CPlayerParameters() __asm__("fn_80251558");

    float unknown656;
    float fMaxHVelocitySneak;                        // 660
    float fMaxHVelocityWalk;                         // 664
    float fMaxHVelocityJog;                          // 668
    float fMaxHVelocityRun;                          // 672
    float fTurnSpeed;                                // 676
    float fAccelerateToFullRunTime;                  // 680
    float fDecelerateFromFullRunTime;                // 684
    float unknown688;
    float fJumpInitialYVelocity;                     // 692
    float fLongJumpInitialYVelocity;                 // 696
    float fLongJumpInitialZVelocity;                 // 700
    float fCancelJumpInitialYVelocity;               // 704
    float fDoubleJumpInitialYVelocity;               // 708
    float fWallJumpInitialYVelocity;                 // 712
    float fWallJumpInitialZVelocity;                 // 716
    float fPulseJumpInitialYVelocity;                // 720
    float fDoubleJumpTimeThresholdTime;              // 724
    float fSuppressGroundPoundTime;                  // 728
    float fYVelocityScaleJumpButtReleased;           // 732
    float fTurnRateWhileJumping;                     // 736
    float fWallGrabTime;                             // 740
    float fWallJumpUserTweakMaxDiffFromWallNormal;   // 744
    float unknown748;
    float fWallJumpMaxAllowedAngleFromWallNormal;    // 752
    float fWallJumpMinVelocityToExecute;             // 756
    float fWallJumpMaxYVelocity;                     // 760
    float fUpwardSpeedToStartSlowingTransition;      // 764
    float unknown768;
    float fAirControlAccelerateToMaxTime;            // 772
    float fAirControlLockoutTime;                    // 776
    float fAirControlFadeInTime;                     // 780
    float fTimeBeforeLandingJumpRegisterWindow;      // 784
    float fTimeBeforePanicBegin;                     // 788
    float fMinTimeBeforeSwanDiveAllowed;             // 792
    float fTimeToProduceLandingReaction;             // 796
    float fTimeToProduceHardLanding;                 // 800
    float fTimeToProduceSplatLanding;                // 804
    float unknown808;
    float fMinFallVelocityToTriggerDamage;           // 812
    float unknown816[2];
    float fFlareKickInitialYVelocity;                // 824
    float fDashUCInitialForward;                     // 828
    float fDashUCInitialAccTime;                     // 832
    float fDashUCDecelTime;                          // 836
    float fSlash1NoCancelTime;                       // 840
    float fSlash2NoCancelTime;                       // 844
    float fSlash3NoCancelTime;                       // 848
    float fSlash2ToRegularSlash3Window;              // 852
    float fSlash3AltNoCancelTime;                    // 856
    float fMaxTurnBetweenSlashes;                    // 860
    float unknown864;
    float fMaxYVelToCancelUppercut;                  // 868
    float unknown872;
    float fGroundBlastHorzVelocityScale;             // 876
    float fGroundBlastYVelocityScale;                // 880
    float unknown884;
    float fPunch3AltMinChargeTime;                   // 888
    float fPunch3AltMaxChargeTime;                   // 892
    float fFuryButtonTimeout;                        // 896
    float fFuryPunchEndHoldTime;                     // 900
    float fFuryMaxPunches;                           // 904
    float unknown908[3];
    float fMaxHVelocityUnderwaterSwim;               // 920
    float fShoreLeapFinalVelocityPush;               // 924
    float fShoreLeapFinalVelocityDecelerateTime;     // 928
    float fWaterBurstLeapInitialYVelocity;           // 932
    float fBurstLeapNoHorzVelocityPitch;             // 936
    float fMaxUnderwaterSwimForce;                   // 940
    float fMaxWaterSurfaceSwimForce;                 // 944
    float fUnderwaterTurnRate;                       // 948
    float fUnderwaterMaxTurnRate;                    // 952
    float fUnderwaterTurnMaxBank;                    // 956
    float fUnderwaterPitchBlend;                     // 960
    float fUnderwaterMaxPitchBlend;                  // 964
    float unknown968;
    float fSurfaceTurnSpeed;                         // 972
    float unknown976[2];
    float fPowerupMaxUnderwaterSwimForce;            // 984
    float fPowerupUnderwaterTurnRate;                // 988
    float fPowerupUnderwaterMaxTurnRate;             // 992
    float fPowerupUnderwaterPitchBlend;              // 996
    float fPowerupUnderwaterMaxPitchBlend;           // 1000
    float fBurstLeapYVelocityStartSlowingAnim;       // 1004
    float fClimbLeapDiagonalInitialXVelocity;        // 1008
    float fClimbLeapDiagonaInitialYVelocity;         // 1012
    float fClimbLeapUpInitialYVelocity;              // 1016
    float fClimbLeapLeftRightInitialXVelocity;       // 1020
    float fClimbLeapLeftRightInitialYVelocity;       // 1024
    float fClimbLeapUpLeftInitialXVelocity;          // 1028
    float fClimbLeapUpLeftInitialYVelocity;          // 1032
    float fPoleSitLeapInitialYVelocity;              // 1036
    float fPoleSitLeapInitialZVelocity;              // 1040
    float fPoleClimbLeapInitialYVelocity;            // 1044
    float fPoleClimbLeapInitialZVelocity;            // 1048
    float fFlyVerticalVelocity;                      // 1052
    float fMaxHVelocityFly;                          // 1056
    float unknown1060;
    float fMaxHVelocityCrouchedCrawling;             // 1064
    float fMaxHVelocityPushing;                      // 1068
    float fMaxHVelocityWallShimmying;                // 1072
    vector3 unknown1076;
    float fWallFacingAngle;                          // 1088
    float fMinVelocity;                              // 1092
    float fWallKnockbackInitialZVelocity;            // 1096
    float fWallKnockbackTimeToDecelerate;            // 1100
    float fFlinchInitialZVelocity;                   // 1104
    float fFlinchTimeToDecelerate;                   // 1108
    float unknown1112;
    float fMaxHVelocityWalkingCarryingActor;         // 1116
    float fJumpCarryingActorInitialYVelocity;        // 1120
    float unknown1124;
    float fMinSpeed;                                 // 1128
    float fMaxSpeed;                                 // 1132
    float fSlidingForceScale;                        // 1136
    float fSlidingSlopeForceScale;                   // 1140
    float fSlidingAutoTurnRate;                      // 1144
    float fSlidingTurnSpeed;                         // 1148
    float fCarvingScaleA;                            // 1152
    float fCarvingScaleB;                            // 1156
    float fBrakingScale;                             // 1160
    float unknown1164[2];
    float fStoneDensity;                             // 1172
    float fStoneDrag;                                // 1176
    float fStoneMaxHVelocity;                        // 1180
    float fStoneAccelerateToFullRunTime;             // 1184
    float fStoneGravityScale;                        // 1188
    float fStoneSideAirContAttenuate;                // 1192
    float fMaxGlideFallSpeed;                        // 1196
    float fGlidingMaxPitch;                          // 1200
    float fGlidingMaximumForwardSpeed;               // 1204
    float fGlidingForwardAcceleration;               // 1208
    float fGlidingMinFallSpeed;                      // 1212
    float fGlidingMaxTurnRate;                       // 1216
    float fGlidingMinGroundClearance;                // 1220
    float unknown1224;
    float fPitchUpMax;                               // 1228
    float fPitchDownMax;                             // 1232
    float fPitchRate;                                // 1236
    float fYawOffsetMax;                             // 1240
    float fYawRate;                                  // 1244
    float fMaxTimeUntilTargetsCleared;               // 1248
    float fMaxTargetRadius;                          // 1252
    float fRange;                                    // 1256
    float fMinInitVerticalSpeed;                     // 1260
    float fMaxInitVerticalSpeed;                     // 1264
    float fMinInitHorizontalSpeed;                   // 1268
    float fMaxInitHorizontalSpeed;                   // 1272
    float fMinTimeBetweenIdleTwitches;               // 1276
    float fMaxTimeBetweenIdleTwitches;               // 1280
    float fWorldSpecificTwitchPercentChance;         // 1284
    float fShockedTime;                              // 1288
    float fInhibitedTimeScale;                       // 1292
    float fBreakValue;                               // 1296
    float fBreakDecreaseTimeout;                     // 1300
    float fBreakIncrease;                            // 1304
    float fBreakDecrease;                            // 1308
    float fBreakValueToBeginShakeMode;               // 1312
    float unknown1316[3];
};

struct CSwing {
    int m_isUsed;
    float unknown4[3];  // a vector

    vector3& Vector() { return reinterpret_cast<vector3&>(unknown4); }
};
// x_std::safe_ptr<CActor> with its constructors and its destructor
class SafeActor : public ActorRef {
public:
    SafeActor() __asm__("__t8safe_ptr1Z6CActor");
    SafeActor(const SafeActor& other) __asm__("__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor");
    ~SafeActor() __asm__("_._t8safe_ptr1Z6CActor");
    SafeActor& operator=(const SafeActor& other) __asm__("__as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor");
};
// The buttons of the player: a CJoystickHandler<CPlayerObject, ePlayerAction, int>
class CPlayerActions {
public:
    class CStatuses {
    public:
        ~CStatuses() __asm__("_._Q25x_std204vector_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus_Q25x_std98allocator_Q268CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_13CActionStatus__");
        int words[4];
    };
    // What a button or a stick does. INFERRED: the names of the members
    struct CAction {
        typedef void (CPlayerObject::*Handler)(float, float);
        unsigned int m_buttons;                // 0
        int unknown4;
        int m_device;                          // 8
        unsigned int m_excludedButtons;        // 12
        int m_kind;                            // 16: 1 for a stick, 4 for a button, 0 for a value only
        Handler m_started;                     // 20
        Handler m_continued;                   // 28
        int unknown36[5];
        float CPlayerObject::*m_value;         // 56
        int m_action;                          // 60: an ePlayerAction
    };
    CPlayerActions() __asm__("fn_80251878");

    int unknown0[5];
    CStatuses m_statuses;  // 20
};
// The last attacks and the last victims, so that one attack does not hit twice
class CRecentPlayerAttacks {
public:
    CRecentPlayerAttacks() __asm__("__ct__20CRecentPlayerAttacksFv");
    ~CRecentPlayerAttacks();
    int words[8];
};
class CRecentVictims {
public:
    CRecentVictims() __asm__("fn_8019A480");
    ~CRecentVictims();
    int words[8];
};
// The fire ball gauntlets
class CVexxFireBallMode {
public:
    CVexxFireBallMode() __asm__("fn_8016673C");
    ~CVexxFireBallMode();
    char unknown0[128];
};
struct CAnyAllocator {
    CAnyAllocator() {}
};
// An x_std::vector of PendingButtonPress
class CPendingButtonPresses {
public:
    CPendingButtonPresses(const CAnyAllocator& allocator = CAnyAllocator()) __asm__("Initialize__10CGeneratorFv");
    ~CPendingButtonPresses() __asm__("_._Q25x_std104vector_Q213CPlayerObject18PendingButtonPress_Q25x_std48allocator_Q213CPlayerObject18PendingButtonPress__");
    int words[4];
};
// An x_std::vector of actors
class CActorPointers {
public:
    CActorPointers(const CAnyAllocator& allocator = CAnyAllocator()) __asm__("__ct__Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__FRCQ25x_std19allocator_P6CActor_");
    ~CActorPointers() __asm__("_._Q25x_std46vector_P6CActor_Q25x_std19allocator_P6CActor__");
    int words[4];
};
// An x_std::list of x_std::safe_ptr<CActor>
class CSafeActors {
public:
    CSafeActors(const CAnyAllocator& allocator = CAnyAllocator()) __asm__("__Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActorRCQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
    ~CSafeActors() __asm__("_._Q25x_stdt4list2Zt8safe_ptr1Z6CActorZQ25x_stdt9allocator1Zt8safe_ptr1Z6CActor");
    int words[5];
};
// An x_std::string that starts empty
class CNameString {
public:
    CNameString() : m_text(m_EmptyData) {}
    ~CNameString() {
        if (m_text != m_EmptyData) {
            Delete();
        }
    }
    operator const char*() const { return m_text; }
    void Delete() __asm__("Delete__Q25x_std6stringFv");
    void Clear() __asm__("clear__Q25x_std6stringFv");
    CNameString& operator=(const char* text) __asm__("__as__Q25x_std6stringFPCc");

    static const char* m_EmptyData __asm__("m_EmptyData__Q25x_std6string");
    const char* m_text;
};
// The actor that the player aims at, and how it is found
struct CTarget {
    CTarget() : m_actor(0), m_angle(0.0f), m_distance(9999999.0f), m_offset(0.0f, 0.0f, 0.0f) {}
    CTarget(CActor* actor, float angle, float distance, const vector3& offset) : m_actor(actor), m_angle(angle), m_distance(distance), m_offset(offset) {}
    void Reset() {
        m_actor = 0;
        m_distance = 9999999.0f;
    }
    bool IsBetter(const CTarget& other) const { return m_distance < other.m_distance; }

    CActor* m_actor;
    float m_angle;
    float m_distance;  // the square of it
    vector3 m_offset;
};
struct CTargetFinder {
    CTargetFinder() : m_owner(0), m_maxAngle(0.0f), m_range(0.0f) {}
    void Consider(CActor* actor);

    int unknown0;
    CActor* m_owner;
    float m_maxAngle;
    float m_range;
    CTarget m_best;
};
// How far the player can bend a part of the body. INFERRED: the name.
// How far a bone may turn from the animation, and how far it is turned now
struct CBoneOverride {
    vector3 m_max;     // 0
    vector3 m_min;     // 12
    vector3 m_angles;  // 24
};
class CInterestManager {
public:
    CInterestManager() __asm__("__ct__16CInterestManagerFv");
    ~CInterestManager();

    char unknown0[24];
    vector3 m_lookAt;     // 24
    int m_hasLookAt;      // 36
    char unknown40[52];
    int m_isActive;       // 92
    float m_blend;        // 96: HeadTrackCallBack: 0 to 1
    float unknown100;  // INFERRED: the gravity effect of the player
    int unknown104[2];
};
// The two actors that the player holds, one with each hand. INFERRED: the name.
struct CTwoActorGrip {
    CActor* m_left;         // 0
    CActor* m_right;        // 4
    int unknown8;
    vector3 m_leftOffset;   // 12
    vector3 m_rightOffset;  // 24
};

// Climbing on walls and bars with inverse kinematics for the hands
class CPlayerClimb {
public:
    CPlayerClimb() __asm__("fn_80251670");
    void StopClimbing() { m_isClimbing = 0; }
    void Setup(CPlayerObject* player);  // INFERRED: the name
    int ShimmyNotClimbing();
    vector3 GetClimbingHandPosition(ePlayerCurrentlyMovingHand);
    int IsClimbingHandStarted(ePlayerCurrentlyMovingHand);
    void LimitArmsForClimbRight(vector3&);
    void LimitArmsForClimbUp(vector3&);
    const matrix4* ClimbingArmIKResolve(const matrix4*, int, ePlayerCurrentlyMovingHand);
    void InitializeAClimbAnimationHandPositionsSlotForIK(eMascotAIMode);
    vector3 ClimbGetNextHandDelta(ePlayerCurrentlyMovingHand);
    void UpdateArmTrackingStatus();
    void SetClimbingMode();
    void SetMonkeyBarClimbingMode();
    int DoClimbingLeap();
    int CanIGrabAWall();
    int MoveActiveClimberProbe();
    void ConstrainArmReach(vector3&);
    void PositionPlayerBetweenClimberProbes();
    int CheckHandsAreNotTooFarApartReleaseIfTheyAre();
    void Update(float);
    void LimitArmMovement(vector3&);
    int GetClimbHandPosSlotFromMode(eMascotAIMode);
    void InitializeClimbAnimationHandPositionsSlotsForIK();
    int GetRelativeHandPositionForAnim(vector3&, ePlayerCurrentlyMovingHand);
    void MonkeyBarIdleAdvance();
    void MonkeyBarForwardAdvance();

    char unknown0[72];
    int unknown72;
    float m_leapTimer;           // 76: ClimbLeapFallAdvance
    int unknown80;
    int m_isClimbing;            // 84: CommonClimbSetup, ClimbExit
    char unknown88[9620];
    int m_handPositionSlot;      // 9708: GetClimbHandPosSlotFromMode
    char unknown9712[72];
    vector3 m_leapVelocity;      // 9784: ClimbLeapFallSetup
    unsigned int m_leapDirection; // 9796: ClimbLeapFallSetup
    int unknown9800;
    float unknown9804;
    char unknown9808[16];
};
// The camera that follows the player
#include "game/camera.hpp"

namespace MiniGame {
// The rules of a mini game. The method table goes on after the one of CActor (0x802B68B8).
class CMiniGameReferee : public CActor {
public:
    virtual int ShouldUpdate() const;                                       // 98
    virtual void fn_8019E950();                                             // 99
    virtual void NotifyOfPlayerCollision(CPlayerObject* player, CActor* other);  // 100
    virtual int NotifyOfActionButtonPress(CPlayerObject* player);           // 101
    virtual int NoCollisionWith(const CPlayerObject* player, const CActor* other) const;  // 102
    virtual void NotifyOfPlayerDamage(CPlayerObject* player, float damage, int kind, CActor* source);  // 103
    virtual void NotifyOfAttackToOtherPlayer(CPlayerObject* player, float damage, int kind, CPlayerObject* other);  // 104
    virtual float DamageMultiplier(const CActor* actor) const;              // 105
    virtual void fn_8019EAC8();                                             // 106
    virtual void ResetHistoryToStartOfGame() const;                         // 107
    virtual void KnockPlayerBack(CPlayerObject* player, const CActor* source, int option) const;  // 108
};
}

class CPlayerObject : public CActor {
public:
    enum ePlayerAction { kNoAction };
    enum PlayerPowerupType { kGlidePowerup };

    CPlayerObject(const char* name, const char* className, const char* geometryFileName);

    virtual const dynamic_cast_info_type* dynamic_cast_info() const;  // 1: fn_80193190
    virtual void Update(float);  // 2
    virtual void HandleRootTranslate(const vector3&);  // 4
    virtual void Render();  // 5
    virtual const matrix4& RenderMatrix(matrix4&) const;  // 6
    virtual void HandleEndOfAnimation();  // 12
    virtual int ShouldBeCarriedBy(const CActor&, const CCollision&) const;  // 21
    virtual CActor* CheckForSpecialCarrier() const;  // 22
    virtual int ShouldCollideWith(const CActor&) const;  // 30
    virtual void HandleBeingCrushed(CActor*);  // 31
    virtual void HandleCollisionToActor(CActor&, CCollision&, CCollisionResponse&);  // 33
    virtual int HandleCollisionFromActor(CActor&, const CCollision&);  // 34
    virtual void HandleEntryIntoRegion(CRegion&);  // 36
    virtual void HandleExitFromRegion(CRegion&);  // 37
    virtual void HandleNudge(unsigned int, float);  // 41
    virtual float BounceBack(CActor&, const CCollision&);  // 44
    virtual int ParseProperty(CTextFileParser&);  // 46
    virtual void Setup();  // 49
    virtual void Begin();  // 50
    virtual void HandleAllResourcesLoaded(CGeometry*);  // 53
    virtual int HandleMessage(CActor*, int, const void*, const void*);  // 54
    virtual void HandleDamage(CDamageInfo&, int);  // 59
    virtual void HandleDeath();  // 60
    virtual int CanPickUp(const CActor&) const;  // 69
    virtual const CActorModeInfo* ModeTable() const;  // 74
    virtual int SetMode(int);  // 76
    virtual int SetMode(const char*);  // 77
    virtual void HandlePlayedSound(const CSoundInfo&, int, int, int);  // 83
    virtual int GetInformationAboutSoundToBePlayed(unsigned int&, vector3&, const CSoundInfo&) const;  // 84
    virtual int PlayAnyModeAnimation();  // 85
    virtual ~CPlayerObject();  // 91
    virtual vector3 CameraTrackingPosition();  // 92
    virtual void HandlePortalCrossed(CPortal*, CActor*);  // 93
    virtual void HandleImpendingPortalCrossing(CPortal*);  // 94
    virtual char* Summarize(char*, int) const;  // 95
    virtual void UpdateDuringPerformance(float);  // 96
    virtual float Noise() const;  // 98
    virtual void SetNoise(float);  // 99

    void InitializeCollisionSpheres();
    void InitializePoleActorList();
    void ManageCamera(float);
    void ManageBattleCam();
    void UpdateBattleCamTargets();
    void UpdateDrowningTimersAndApplyAnyDamage(float);
    void AccelerateToDesiredHorizontalVelocity(float, float);
    float CurrentMaxHorizontalVelocity() const;
    float ReduceVelocity(float);
    void CalculateUnitForwardAlongGround(int, const vector3&);
    void TurnPlayerWhileMonkeybarClimbing(float);
    void CalculateDesiredChangeInYawScreenRelative();
    float AirControlSideAttenuation();
    void CalculateGlidingTurning(float);
    void LandFromGlide();
    void CalculateAirborneMovement(float, int);
    float CalculateDesiredHorizontalVelocityScale() const;
    void TurnBodyInFirstPersonMode(float);
    void MoveActiveHandPoleClimbing(float);
    int KeepOnPoleWhileSittingOnIt();
    void SetupFireBounce();
    vector3 GetPositionBetweenClimbers();
    int MovePlayerWhileShimmyingOrClimbing(vector3, float);
    int GrabLedge(CActor*, const CCollision&);
    void GetTrue2DDistanceBetweenHandsIntoClimbState();
    void GetClimbState();
    int GrabCliff(CActor*, const CCollision&, float);  // the callers pass a number that the PS2 signature does not have
    void HandleKnockedBackSphereCollision(CActor&, CCollision&, CCollisionResponse&);
    void HandleFlinch(const vector3&);
    int NonFootSphereHittingGround(const CCollision&) const;
    void HandleJoystickMovementAxes(float, float);
    int AttemptToHandleCrouchButtonPress();
    int CanGoToFirstPersonMode();
    void UpdateFPCameraPosition();
    void FirstPersonOn();
    int EnterWater();
    void ExitWater();
    void Bank(float, float, float);
    float UpdateSwimForce();
    int GoFromSwimmingToStanding();
    int CheckForLeapingFromWaterToShore(const CCollision&);
    void CheckForPoleActorCollisions();
    float ComputeRelativeToPoleYaw(const CActor*) const;
    void GrabPole(CActor*);
    vector3 PositionBetweenHandsOnPole() const;
    int AttemptCliffGrab();
    void HandleFlyModeJustStarted(float, float);
    int PlayerFacingWall(const vector3&, const float&) const;
    void BeginPushing(const CCollision&, CActor*);
    float WallJumpFacing(vector3) const;
    int KeepOnPoleWhileClimbingIt(float);  // the callers pass a number that the PS2 signature does not have
    int GroundClearanceToGlide();
    void Fall(int);
    void LandFromFallMode();
    int CheckForFeetHangingOverEdge(const CCollision&) const;
    void HandleFeetHangingOverEdge(const CCollision&);
    int CheckForGroundJustBelowFeet(CCollision&);
    int WallInFrontOfPlayer(const CCollision&) const;
    int HandleFootSphereCollision(const CCollision&, float);
    vector3 CalculateRedirectedStepParallelToWall(const CCollision&, float) const;
    int HandleFootSphereWALLCollision(CCollision&, float);
    void GrabWall(const CCollision&);
    int FeelAboutForWallGrabSuitability(const CCollision&) const;
    int ShouldGrabWall(const CCollision&, const CActor&) const;
    int ShouldGoToWallSneak(CCollision&, const CActor&) const;
    void GoToWallSneak(const CCollision&);
    int ShouldDoWallKnockback(const CCollision&, const CActor&) const;
    int ShouldBeginPushing(const CCollision&, const CActor&) const;
    int HandleWallCollision(const CCollision&, CActor&);
    int InGroundWalkingMode() const;
    int PickUpNearbyCarryableActor();
    int CanCarryActor(const CActor&);
    void LiftActor(CActor*);
    void SetCarriedActorPositionRotation();
    void ThrowCarriedActor();
    void DropCarriedActor();
    int ActivateNearbyInteractiveActor();
    void ActivateAutoTargetSystem();
    void ManageInhibitedState(float);
    vector3 GetLiftActorPositionForTime(float);
    float CurrentRateOfDeceleration() const;
    void SetCollisionForMode();
    void UpdatePendingButtonPresses(float);
    int AttemptToHandleButtonPress(int);
    int AttemptToHandleUppercut();
    int AttemptToHandlePulseJump();
    int AttemptToHandleActionButtonPress();
    int AttemptToHandleJumpButtonPress();
    void LoseCurrentPowerup();
    void GivePowerup(CPlayerObject::PlayerPowerupType);
    void UpdateWalkAnimPair();
    int CanStandFromCrouch();
    float DesiredLookAtYCoordinateOffset(float) const;
    void UpdateCameraTrackingYCoordinate(float, float);
    void UpdateCameraTrackingPosition(float);
    CJinxedCamera* GetBlendedCamera();
    void HandleKnocked();
    void Initialize();
    void SetDrowningTimer(float);
    float RunningDownhill() const;
    int GetRandomIdleTwitchAnimMode();
    int PointIsWithinSameFluidRegionAsPlayer(const vector3&) const;
    int ApproximateNearbyWaterSurface(float&, const float&) const;
    void SnapToNearbyGround();
    void ManageSinkingIntoGroundState();
    void DiveFromWaterSurface();
    void InitializeBoneOverrides();
    void UpdateHeadTracking(float);
    const matrix4* ActualArmTrackEnemyCallBack(const matrix4*, const matrix4*, const vector3&, int, ePlayerCurrentlyMovingHand);
    void CommonClimbAdvance(vector3&);
    int JinxCanStandHere(float);  // the callers pass a number that the PS2 signature does not have
    void LedgeShimmyCommonAdvance(vector3&);
    int LeapFindAndHugWall();
    void BlendRelativeHandMidpoint();
    void SlideDownSlope();
    void SlopeSlideAdvanceNormal(float);
    const matrix4* ActualLeaningRootBoneCallBack(const matrix4*, const matrix4*, int);
    const matrix4* ActualLeaningSpineBoneCallBack(const matrix4*, const matrix4*, int);
    void UpdateLeaning(float);
    int CheckForDropFromWall();
    void ManageVelocityOverride(float);
    void SetupPlayerShadowLightPosition();
    const CActorModeInfo* PrivateModeTable();
    void DeleteWallClimbers();
    void LockoutAirControl(float);
    void UpdateAirControlLockout(float);
    int TestForGoingToPoleSit();
    void BeginDangling(CActor*, int);
    int IsFlinching();
    void BattleCamOff();
    void PlayerPrintDebugInfo();
    int IsOnWaterSurface() const;
    int WasInWater() const;
    void UpdateSwimStrokes(float);
    float SwimForceScale();
    float SwimmingTurnRate();
    float FrictionUnderfoot() const;
    float PoleTopExtent(CActor*);
    float PoleBottomExtent(CActor*);
    float DistanceFromRootToBottomOfFeet() const;
    void TurnPlayerByRadians(float);
    const PlayerModeDataStruct* GetModeData(eMascotAIMode) const;
    void SetModeData(const PlayerModeDataStruct*);
    void SetStepping(int, float, float);
    int ShouldBeginGliding();
    int SurfaceIsWall(vector3) const;
    int DetermineCurrentWalkMode() const;
    int InFallingMode() const;
    int CheckForCarriedActorDisappearing();
    int ActorProximityAllowsActivation(const CActor&) const;
    void StartAttack(CPlayerAttack::PlayerAttackType);
    void ContactWithInhibitor(CActor*);
    void UpdateInhibitorBreakValue(float, int);
    float GetLiftActorRotationForTime(float);
    void UpdateTimeSinceLastLanding(float);
    void SetSuggestedDeathMode(eMascotAIMode);
    void AddPendingButtonPress(ePlayerAction);
    int AttemptToHandleFlareKick();
    int AttemptToHandleSwanDive();
    void ZeroPitchAndRoll();
    CJinxedCamera* GetJinxedCamera();
    void HandleCreatureAttacked(CPlayerAttack::PlayerAttackType, CCreature*, int);
    void StartCrushResponse(CActor*);
    void UpdateCrushResponse(float);
    int ModeAfterSkidComplete();
    void PauseDrowningTimer(int);
    float RunningUphill() const;
    void TwitchIdleAnimsOff();
    void SetTwitchAnimTimer();
    int BeginIdleTwitchAnim(float);
    int TestForJoystickDirectionSnap() const;
    CActor* GetMiniGameAI() const;
    int DesiredWalkAnimPair(float, float&) const;
    void AdvanceSwimBob(float);
    int PointIsInFluidRegion(const vector3&) const;
    void EnsureMinimumDistanceBelowWaterSurface();
    void MovedByLinkEvent();
    void CommonClimbSetup();
    void ClimbLeap(vector3);
    int IsCollisionClimbable(const CCollision&) const;
    int SlidesOnSurface(const CCollision&) const;
    void UpdateFootTracking(float);
    void SetVelocityOverride(const vector3&, float, int);
    float GetVelocityOverrideRemaining() const;
    int AttemptToHandleMightyGauntlets();
    void InitializeInventory();
    void HandleFirstPersonToggle(float, float);
    // Handlers of the buttons (table s_actions)
    void fn_80196814(float, float);
    void fn_801968CC(float, float);
    void fn_801968D4(float, float);
    void fn_801979BC(float, float);
    void fn_80196948(float, float);
    void fn_8019696C(float, float);
    void FirstPersonOff();
    void BattleCamOn();
    void NoHeightTuningOnJump();
    int HealthInHistory();
    void SetHealthInHistory(int);
    int LivesLeft();
    void SetLivesLeft(int);
    void EndAttack();
    void AddNoise(float noise);
    void OrientPlayerOnCliff();
    void CalculateGlidingVelocity(float time);
    int JinxCanStandHere();

    // The functions of the modes and of the bones. They have no object of their own: the player is the first argument, or behind the last.
    static void IdleAdvance(CActor&, float);
    static void SneakAdvance(CActor&, float);
    static void WalkAdvance(CActor&, float);
    static void JogAdvance(CActor&, float);
    static void RunAdvance(CActor&, float);
    static void StoneRunAdvance(CActor&, float);
    static void PushAdvance(CActor&, float);
    static void SkidAdvance(CActor&, float);
    static void FirstPersonSetup(CActor&);
    static void FirstPersonAdvance(CActor&, float);
    static void FirstPersonWaterSetup(CActor&);
    static void FirstPersonWaterAdvance(CActor&, float);
    static void FlySetup(CActor&);
    static void FlyAdvance(CActor&, float);
    static void JumpAdvance(CActor&, float);
    static void FallAdvance(CActor&, float);
    static void GlideSetup(CActor&);
    static void GlideAdvance(CActor&, float);
    static void LongJumpSetup(CActor&);
    static void LedgePullupSetup(CActor&);
    static void LedgePullupAdvance(CActor&, float);
    static void GroundBlastAdvance(CActor&, float);
    static void PunchAttackSetup(CActor&);
    static void PunchAttackAdvance(CActor&, float);
    static void FuryAttackAdvance(CActor&, float);
    static void Punch3AltChargeHoldAdvance(CActor&, float);
    static void DashUppercutAdvance(CActor&, float);
    static void WaterSurfaceIdleSetup(CActor&);
    static void WaterSurfaceIdleAdvance(CActor&, float);
    static void WaterSurfaceSwimAdvance(CActor&, float);
    static void UnderwaterIdleAdvance(CActor&, float);
    static void UnderwaterSwimAdvance(CActor&, float);
    static void WaterBurstLeapSetup(CActor&);
    static void WaterNormalLeapAdvance(CActor&, float);
    static void PoleClimbSetup(CActor&);
    static void PoleClimbOnAdvance(CActor&, float);
    static void PoleIdleAdvance(CActor&, float);
    static void PoleDownAdvance(CActor&, float);
    static void PoleClimbAdvance(CActor&, float);
    static void PoleSitSetup(CActor&);
    static void PoleSitAdvance(CActor&, float);
    static void PoleSitLeapSetup(CActor&);
    static void WallJumpFallAdvance(CActor&, float);
    static void FlareKickSetup(CActor&);
    static void LiftActorAdvance(CActor&, float);
    static void IdleCarryingActorAdvance(CActor&, float);
    static void WalkCarryingActorAdvance(CActor&, float);
    static void ThrowActorAdvance(CActor&, float);
    static void DeathAdvance(CActor&, float);
    static void OnFireAdvance(CActor&, float);
    static void ShockedAdvance(CActor&, float);
    static void InhibitorShakeSetup(CActor&);
    static void SumoGrabAdvance(CActor&, float);
    static void DangleAdvance(CActor&, float);
    static void LosePowerupAdvance(CActor&, float);
    static void SkidToStopAdvance(CActor&, float);
    static void WallSneakIdleAdvance(CActor&, float);
    static void WallSneakMoveAdvance(CActor&, float);
    static void WallSneakPeekAdvance(CActor&, float);
    static const matrix4* HeadTrackCallBack(const matrix4*, const matrix4*, const vector3&, int, void*);
    static const matrix4* IdentityBoneCallBack(const matrix4*, const matrix4*, const vector3&, int, void*);
    static const matrix4* ClimbingRightHandBoneCallBack(const matrix4*, const matrix4*, const vector3&, int, void*);
    static const matrix4* ClimbingLeftHandBoneCallBack(const matrix4*, const matrix4*, const vector3&, int, void*);
    static const matrix4* ClimbingLegsBoneCallBack(const matrix4*, const matrix4*, const vector3&, int, void*);
    static void ClimbIdleAdvance(CActor&, float);
    static void ClimbSetup(CActor&);
    static void LedgeShimmyRightAdvance(CActor&, float);
    static void LedgeShimmyLeftAdvance(CActor&, float);
    static void LedgeShimmyExit(CActor&);
    static void LedgeHangAdvance(CActor&, float);
    static void ClimbDownAdvance(CActor&, float);
    static void ClimbLeapAnticipateSetup(CActor&);
    static void ClimbLeapFallSetup(CActor&);
    static void ClimbLeapCatchSetup(CActor&);
    static void ClimbLeapFallAdvance(CActor&, float);
    static void ClimbLeapCatchAdvance(CActor&, float);
    static void MonkeyBarForwardSetup(CActor&);
    static void MonkeyBarForwardExit(CActor&);
    static void MonkeyBarIdleExit(CActor&);
    static void SlopeSlideAdvance(CActor&, float);
    static void LeaningRootBoneCallBack(const matrix4*, const matrix4*, const vector3&, int, void*);
    static void LeaningSpineBoneCallBack(const matrix4*, const matrix4*, const vector3&, int, void*);
    static const matrix4* FootTrackingBoneCallBack(const matrix4*, const matrix4*, const vector3&, int, void*);
    static void* Make(const char*, const char*, const char*);
    static void LinkEventModeSetup(CActor&);
    static void IdleSetup(CActor&);
    static void IdleExit(CActor&);
    static void SneakSetup(CActor&);
    static void SneakExit(CActor&);
    static void WalkSetup(CActor&);
    static void WalkExit(CActor&);
    static void JogSetup(CActor&);
    static void JogExit(CActor&);
    static void RunSetup(CActor&);
    static void RunExit(CActor&);
    static void StoneRunSetup(CActor&);
    static void StoneRunExit(CActor&);
    static void PushSetup(CActor&);
    static void PushExit(CActor&);
    static void CrouchedIdleSetup(CActor&);
    static void CrouchedIdleAdvance(CActor&, float);
    static void CrouchedIdleExit(CActor&);
    static void SkidSetup(CActor&);
    static void SkidExit(CActor&);
    static void FirstPersonExit(CActor&);
    static void FirstPersonWaterExit(CActor&);
    static void FlyExit(CActor&);
    static void JumpSetup(CActor&);
    static void JumpExit(CActor&);
    static void DoubleJumpSetup(CActor&);
    static void FallSetup(CActor&);
    static void FallExit(CActor&);
    static void DeadFallingSetup(CActor&);
    static void DeadFallingAdvance(CActor&, float);
    static void DeadFallingExit(CActor&);
    static void GlideExit(CActor&);
    static void LedgePullupExit(CActor&);
    static void GroundBlastSetup(CActor&);
    static void GroundBlastExit(CActor&);
    static void PunchAttackExit(CActor&);
    static void FuryAttackSetup(CActor&);
    static void FuryAttackExit(CActor&);
    static void FuryEndSetup(CActor&);
    static void FuryEndExit(CActor&);
    static void Punch3AltChargeSetup(CActor&);
    static void Punch3AltChargeAdvance(CActor&, float);
    static void Punch3AltChargeExit(CActor&);
    static void Punch3AltChargeHoldSetup(CActor&);
    static void Punch3AltChargeHoldExit(CActor&);
    static void UppercutSetup(CActor&);
    static void UppercutAdvance(CActor&, float);
    static void DashUppercutSetup(CActor&);
    static void DashUppercutExit(CActor&);
    static void WaterSurfaceIdleExit(CActor&);
    static void WaterSurfaceSwimSetup(CActor&);
    static void WaterSurfaceSwimExit(CActor&);
    static void UnderwaterIdleSetup(CActor&);
    static void UnderwaterIdleExit(CActor&);
    static void UnderwaterSwimSetup(CActor&);
    static void UnderwaterSwimExit(CActor&);
    static void WaterBurstLeapAdvance(CActor&, float);
    static void WaterBurstLeapExit(CActor&);
    static void WaterNormalLeapSetup(CActor&);
    static void WaterNormalLeapExit(CActor&);
    static void WaterLeapToShoreSetup(CActor&);
    static void WaterLeapToShoreAdvance(CActor&, float);
    static void WaterLeapToShoreExit(CActor&);
    static void PoleIdleSetup(CActor&);
    static void PoleClimbOnSetup(CActor&);
    static void PoleClimbOnExit(CActor&);
    static void PoleClimbExit(CActor&);
    static void PoleSitExit(CActor&);
    static void PoleClimbLeapSetup(CActor&);
    static void WallGrabSetup(CActor&);
    static void WallGrabAdvance(CActor&, float);
    static void WallGrabExit(CActor&);
    static void WallJumpSetup(CActor&);
    static void WallJumpFallSetup(CActor&);
    static void PulseJumpSetup(CActor&);
    static void SSlideBellySplatSetup(CActor&);
    static void SSlideBellySplatAdvance(CActor&, float);
    static void SSlideBellySplatExit(CActor&);
    static void FlareKickAdvance(CActor&, float);
    static void FlareKickExit(CActor&);
    static void SwanDiveSetup(CActor&);
    static void SwanDiveAdvance(CActor&, float);
    static void SwanDiveExit(CActor&);
    static void CrouchedSkidSetup(CActor&);
    static void CrouchedSkidAdvance(CActor&, float);
    static void CrouchedSkidExit(CActor&);
    static void NudgedIntentionalSetup(CActor&);
    static void NudgedIntentionalExit(CActor&);
    static void NudgedUnintentionalSetup(CActor&);
    static void NudgedUnintentionalExit(CActor&);
    static void NudgedWaterSetup(CActor&);
    static void NudgedWaterAdvance(CActor&, float);
    static void NudgedWaterExit(CActor&);
    static void KnockedBackAdvance(CActor&, float);
    static void KnockedBackLandAdvance(CActor&, float);
    static void KnockedBackGetupAdvance(CActor&, float);
    static void FlinchSetup(CActor&);
    static void FlinchAdvance(CActor&, float);
    static void FlinchExit(CActor&);
    static void LiftActorSetup(CActor&);
    static void LiftActorExit(CActor&);
    static void IdleCarryingActorSetup(CActor&);
    static void IdleCarryingActorExit(CActor&);
    static void WalkCarryingActorSetup(CActor&);
    static void WalkCarryingActorExit(CActor&);
    static void JumpCarryingActorSetup(CActor&);
    static void JumpCarryingActorAdvance(CActor&, float);
    static void FallCarryingActorSetup(CActor&);
    static void FallCarryingActorAdvance(CActor&, float);
    static void ThrowActorSetup(CActor&);
    static void ThrowActorExit(CActor&);
    static void WallKnockbackSetup(CActor&);
    static void WallKnockbackAdvance(CActor&, float);
    static void WallKnockbackExit(CActor&);
    static void DeathSetup(CActor&);
    static void DeathExit(CActor&);
    static void FallToDeathSetup(CActor&);
    static void FallToDeathAdvance(CActor&, float);
    static void FallToDeathExit(CActor&);
    static void OnFireSetup(CActor&);
    static void OnFireExit(CActor&);
    static void PutHeartInGateSetup(CActor&);
    static void PutHeartInGateAdvance(CActor&, float);
    static void CelebrateHeartSetup(CActor&);
    static void CelebrateHeartAdvance(CActor&, float);
    static void SoftLandingSetup(CActor&);
    static void SoftLandingAdvance(CActor&, float);
    static void SoftLandingExit(CActor&);
    static void HardLandingSetup(CActor&);
    static void HardLandingAdvance(CActor&, float);
    static void HardLandingExit(CActor&);
    static void CancelJumpSetup(CActor&);
    static void CancelJumpAdvance(CActor&, float);
    static void ShockedSetup(CActor&);
    static void ShockedExit(CActor&);
    static void InhibitorShakeAdvance(CActor&, float);
    static void InhibitorShakeExit(CActor&);
    static void InhibitorBreakExit(CActor&);
    static void DangleSetup(CActor&);
    static void DangleExit(CActor&);
    static void InteractSetup(CActor&);
    static void InteractAdvance(CActor&, float);
    static void WaitForAnimEndThenGoToIdleMode(CActor&, float);
    static void GetPowerupSetup(CActor&);
    static void GetPowerupAdvance(CActor&, float);
    static void GetGlidePowerupExit(CActor&);
    static void GetStonePowerupExit(CActor&);
    static void GetSwimPowerupExit(CActor&);
    static void LosePowerupSetup(CActor&);
    static void LosePowerupExit(CActor&);
    static void LoseGlidePowerupSetup(CActor&);
    static void LoseGlidePowerupAdvance(CActor&, float);
    static void LoseGlidePowerupExit(CActor&);
    static void LoseSwimPowerupSetup(CActor&);
    static void LoseSwimPowerupAdvance(CActor&, float);
    static void LoseSwimPowerupExit(CActor&);
    static void LoseStonePowerupSetup(CActor&);
    static void LoseStonePowerupAdvance(CActor&, float);
    static void LoseStonePowerupExit(CActor&);
    static void MountAdvance(CActor&, float);
    static void WarpGateModeAdvance(CActor&, float);
    static void CinemaCrouchSetup(CActor&);
    static void CinemaCrouchExit(CActor&);
    static void SkidToStopSetup(CActor&);
    static void SkidToStopExit(CActor&);
    static void WallSneakIdleSetup(CActor&);
    static void WallSneakIdleExit(CActor&);
    static void WallSneakMoveSetup(CActor&);
    static void WallSneakMoveExit(CActor&);
    static void WallSneakPeekSetup(CActor&);
    static void WallSneakPeekExit(CActor&);
    static void IgniteGauntletsSetup(CActor&);
    static void IgniteGauntletsAdvance(CActor&, float);
    static void IgniteGauntletsExit(CActor&);
    static void SmartBombSetup(CActor&);
    static void SmartBombAdvance(CActor&, float);
    static void SmartBombExit(CActor&);
    static void ClimbIdleSetup(CActor&);
    static void ClimbIdleExit(CActor&);
    static void ClimbRightSetup(CActor&);
    static void ClimbLeftSetup(CActor&);
    static void ClimbAdvance(CActor&, float);
    static void ClimbRightAdvance(CActor&, float);
    static void ClimbLeftAdvance(CActor&, float);
    static void ClimbExit(CActor&);
    static void LedgeShimmyLeftSetup(CActor&);
    static void LedgeShimmyRightSetup(CActor&);
    static void LedgeHangSetup(CActor&);
    static void LedgeHangExit(CActor&);
    static void ClimbDownSetup(CActor&);
    static void ClimbDownExit(CActor&);
    static void ClimbLeapAnticipateAdvance(CActor&, float);
    static void ClimbLeapAnticipateExit(CActor&);
    static void ClimbLeapFallExit(CActor&);
    static void ClimbLeapCatchExit(CActor&);
    static void MonkeyBarForwardAdvance(CActor&, float);
    static void MonkeyBarIdleSetup(CActor&);
    static void MonkeyBarIdleAdvance(CActor&, float);
    static void SlopeSlideSetup(CActor&);
    static void SlopeSlideExit(CActor&);

    int m_fireCount;                         // 616: OnFireSetup
    int unknown620;
    float m_twitchAnimTimer;                 // 624: SetTwitchAnimTimer
    int m_flashTexture;                      // 628: Render
    int m_flashInterval;                     // 632: Render
    int m_flashOn;                           // 636: Render
    int m_flashOff;                          // 640: Render
    float unknown644;
    CActor* m_miniGameAI;                    // 648: GetMiniGameAI
    int unknown652;
    CPlayerParameters m_parameters;          // 656
    CPlayerActions unknown1328;                   // 1328: the button handlers: a CJoystickHandler
    int m_joystickNumber[2];                 // 1364: CJoystick
    int unknown1372[2];
    int unknown1380;
    int unknown1384[4];                      // 1384
    SafeActor m_target;                       // 1400: ActivateAutoTargetSystem
    int m_furyEnds;                          // 1412: FuryAttackAdvance
    float m_furyTimer;                       // 1416: FuryAttackAdvance
    int m_furyHand;                          // 1420: FuryAttackAdvance: 1 or 2
    int m_furyPunches;                       // 1424: FuryAttackAdvance
    float m_horizontalSpeed;                 // 1428: ReduceVelocity
    int unknown1432;
    float m_yawStep;                         // 1436
    float m_pitchStep;                       // 1440
    float m_stickX;                          // 1444: HandleJoystickMovementAxes
    float m_stickY;                          // 1448: HandleJoystickMovementAxes
    int unknown1452;
    int m_livesItem;                         // 1456: LivesLeft: the history item
    int m_healthItem;                        // 1460: HealthInHistory: the history item
    int unknown1464;
    int m_playerIndex;                       // 1468
    vector3 m_heading;                       // 1472
    vector3 unknown1484;
    float m_stickAngle;                      // 1496: HandleJoystickMovementAxes
    vector3 m_climbOffsets[30];              // 1500: the hand position in each frame of the climb
    float m_climbLeans[30];                  // 1860
    int unknown1980;
    int unknown1984;
    int unknown1988;
    CRecentPlayerAttacks m_recentAttacks;                  // 1992: CRecentPlayerAttacks
    CRecentVictims m_recentVictims;                  // 2024: CRecentVictims
    vector3 m_velocityOverride;              // 2056: SetVelocityOverride
    float m_velocityOverrideTime;            // 2068: SetVelocityOverride
    int m_velocityOverrideKind;              // 2072: SetVelocityOverride
    float m_velocityOverrideDeceleration;    // 2076: SetVelocityOverride
    CNameString m_entrance;                  // 2080: an x_std::string
    float unknown2084;
    float m_drowningTimer;                   // 2088: SetDrowningTimer
    float m_drowningRate;                    // 2092: PauseDrowningTimer: 0 or 1
    float unknown2096;
    float unknown2100;
    float unknown2104;
    int unknown2108;
    int m_isDying;                           // 2112: DeathSetup
    float m_timeSinceLanding;                // 2116: UpdateTimeSinceLastLanding
    float m_desiredSpeed;                    // 2120
    int unknown2124;
    int unknown2128;
    int unknown2132;
    vector3 unknown2136;
    SafeActor m_camera;                       // 2148: GetJinxedCamera
    vector3 m_trackingOffset;                // 2160: UpdateCameraTrackingPosition
    float m_lookAtOffset;                    // 2172: UpdateCameraTrackingYCoordinate
    float m_carryOffset;                     // 2176: UpdateCameraTrackingYCoordinate
    float m_trackingY;                       // 2180: UpdateCameraTrackingYCoordinate
    float m_slowTrackingTime;                // 2184: UpdateCameraTrackingYCoordinate
    float m_trackingRate;                    // 2188: UpdateCameraTrackingYCoordinate
    int m_battleCamIsOn;                     // 2192: BattleCamOn
    float m_cliffGrabDelay;                  // 2196: AttemptCliffGrab, ClimbLeap
    float unknown2200;
    vector3 unknown2204;
    float unknown2216;
    int m_powerup;                           // 2220: LoseCurrentPowerup, fPowerupMaxUnderwaterSwimForce; 0 for none
    float unknown2224[2];
    float m_glideSpeed;                      // 2232
    float m_glidePitch;                      // 2236: CalculateGlidingMovement: in degrees
    float unknown2240;
    CCollision* m_groundCollision;           // 2244
    CCollision m_ground;                     // 2248
    float m_groundFriction;                  // 2352: FrictionUnderfoot
    vector3 m_moveDirection;                 // 2356
    vector3 m_groundForward;                 // 2368: CalculateUnitForwardAlongGround
    int unknown2380;
    vector3 m_groundNormals[5];              // 2384
    vector3 m_averageGroundNormal;           // 2444
    int m_touchedSolid;                      // 2456: HandleCollisionToActor
    int unknown2460;
    unsigned int unknown2464;
    int unknown2468;
    int unknown2472[3];
    CWallClimber* m_leftClimber;             // 2484: DeleteWallClimbers
    CWallClimber* m_rightClimber;            // 2488: DeleteWallClimbers
    int unknown2492;
    vector3 unknown2496;
    vector3 unknown2508;
    vector3 unknown2520;
    vector3 unknown2532;
    int unknown2544;
    int unknown2548;
    int unknown2552;
    float unknown2556;
    float unknown2560;
    float unknown2564;
    vector3 unknown2568;
    float unknown2580;
    vector3 unknown2584;
    vector3 unknown2596;
    int unknown2608;
    int unknown2612;
    int unknown2616;
    int m_animationMode;                     // 2620: the mode whose animation plays, for PlayAnyModeAnimationFrom
    int unknown2624;
    float unknown2628;
    int unknown2632;
    CPendingButtonPresses m_pendingButtonPresses;           // 2636: a vector of PendingButtonPress
    unsigned int m_allowedActions;           // 2652: CVexxConstraintLinkEvent
    float unknown2656;
    int m_movingHand;                        // 2660: ePlayerCurrentlyMovingHand; 2 for none
    int unknown2664;
    unsigned int unknown2668;
    int unknown2672;
    float unknown2676;
    float unknown2680;
    float unknown2684;
    CActorPointers unknown2688;                      // 2688: a vector of actors
    CActor* m_pole;                          // 2704: GrabPole
    float unknown2708;
    vector3 unknown2712[3];
    float m_poleYaw;                         // 2748: ComputeRelativeToPoleYaw
    CActor* m_pushedActor;                   // 2752: BeginPushing
    CSafeActors m_inhibitors;                     // 2756: ContactWithInhibitor: a list of ActorRef
    int m_wasInhibited;                      // 2776: ManageInhibitedState
    float m_inhibitorDecayTime;              // 2780: UpdateInhibitorBreakValue
    float m_inhibitorBreakValue;             // 2784: UpdateInhibitorBreakValue
    SafeActor unknown2788;
    int unknown2800;
    int unknown2804;
    float unknown2808;
    float m_airControl;                      // 2812: UpdateAirControlLockout
    float m_airControlLockoutTime;           // 2816: LockoutAirControl
    int m_touchFrame;                        // 2820: HandleCollisionToActor
    float unknown2824;
    int unknown2828;
    int unknown2832;
    int unknown2836;
    CTargetFinder m_targetFinder;           // 2840: ActivateAutoTargetSystem
    float unknown2880;
    SafeActor m_message;                      // 2884
    int m_groundHits;                        // 2896: HandleCollisionToActor
    CCollision m_footCollision;              // 2900: HandleCollisionToActor
    int m_touches;                           // 3004: HandleCollisionToActor
    int m_blockingTouches;                   // 3008: HandleCollisionToActor
    float unknown3012[3];
    int unknown3024;
    float unknown3028;
    int unknown3032;
    int unknown3036;
    int m_walkPair;                          // 3040: UpdateWalkAnimPair; 0 for none
    float m_speedHistory[25];                // 3044
    int unknown3144;
    CSwing m_swings[5];                      // 3148
    float m_swingTime;                       // 3228
    float unknown3232;
    float m_swimForce;                       // 3236: UpdateSwimForce
    float m_swimBobAngle;                    // 3240: AdvanceSwimBob
    int m_isDead;                            // 3244: HandleDeath
    CGeometry* unknown3248;  // INFERRED: the geometry that waits while the other one of the two is in use
    float m_grabDelay;                       // 3252
    CCollision m_wall;                       // 3256
    int unknown3360;
    float unknown3364;
    float unknown3368;
    int m_isCarrying;                        // 3372: LiftActor, DropCarriedActor
    CActor* m_carried;                       // 3376: LiftActor, ThrowCarriedActor
    int m_carryPoint;                        // 3380: LiftActor
    vector3 m_liftPosition;                  // 3384: LiftActorAdvance
    vector3 unknown3396;
    float m_liftYaw;                         // 3408: LiftActor
    float m_firstPersonYaw;                  // 3412: FirstPersonSetup
    float m_lookYaw;                         // 3416: first person view
    float m_lookPitch;                       // 3420: first person view
    vector3 m_lookTarget;                    // 3424: UpdateFPCameraPosition
    vector3 m_lookPosition;                  // 3436: UpdateFPCameraPosition
    int m_bodyIsTurning;                     // 3448: TurnBodyInFirstPersonMode
    float unknown3452;
    int m_firstPersonIsOff;                  // 3456: FirstPersonOff
    float unknown3460[2];
    float m_crushTimer;                      // 3468: StartCrushResponse
    SafeActor unknown3472;
    float unknown3484;
    CVexxFireBallMode m_gauntlets;                   // 3488: CVexxFireBallMode
    int unknown3616;
    CBoneOverride m_bones[4];                // 3620: InitializeBoneOverrides, HeadTrackCallBack: 0 is the head
    int unknown3764;
    matrix4 m_boneMatrix;                    // 3768: the bone callbacks return it
    CInterestManager m_interests;            // 3832
    CPlayerClimb m_climb;                    // 3944
    CCollision unknown13768;
    char unknown13872[144];
    float unknown14016;
    char unknown14020[284];
    vector3 unknown14304[2];                 // INFERRED: the place of the body between the hands: wanted, and now
    int unknown14328[2];
    float unknown14336;
    CTwoActorGrip m_grip;                    // 14340: GrabLedge: also one ledge
    int unknown14376[2];
    CPlayerObject* unknown14384;
    vector3 m_autoTarget;                    // 14388: ActivateAutoTargetSystem
    int m_hasAutoTarget;                     // 14400: ActivateAutoTargetSystem
    int unknown14404;
    int unknown14408;
    int unknown14412;
    float unknown14416[2];
    vector3 unknown14424;
    float unknown14436;
    float unknown14440;
    vector3 unknown14444;
    float unknown14456;
    float unknown14460;
    int unknown14464[4];
};

#ifdef TARGET_GC
#define PLAYER_OFFSET(member, offset) \
    typedef char CPlayerObject_##member##_is_at_##offset[(unsigned int)&reinterpret_cast<CPlayerObject*>(0)->member == offset ? 1 : -1]
typedef char CPlayerObject_has_14480_bytes[sizeof(CPlayerObject) == 14480 ? 1 : -1];
PLAYER_OFFSET(m_parameters, 656);
PLAYER_OFFSET(m_target, 1400);
PLAYER_OFFSET(m_climbLeans, 1860);
PLAYER_OFFSET(m_camera, 2148);
PLAYER_OFFSET(m_groundNormals, 2384);
PLAYER_OFFSET(m_pole, 2704);
PLAYER_OFFSET(m_footCollision, 2900);
PLAYER_OFFSET(m_carried, 3376);
PLAYER_OFFSET(m_interests, 3832);
PLAYER_OFFSET(m_grip, 14340);
PLAYER_OFFSET(unknown14460, 14460);
#undef PLAYER_OFFSET
#endif

#endif
