#ifndef GAME_CREATURE_CLASS_HPP
#define GAME_CREATURE_CLASS_HPP

// CCreature: every enemy and every boss. It adds modes with a purpose (idle, patrol, approach, attack, stunned, ...), targets and
// the reactions to the player to CActor.
//
// Evidence. Names, parameters and order of the virtual functions: slots 98 to 211 of the retail method table (lbl_802C2830) with the
// symbols of the PS2 build. Offsets: the constructor (fn_801C3840, fn_801C35DC), the destructor and the property tables of
// ParseProperty. "property" gives the name in those tables; the word for it is INFERRED from the letters and from the code that
// uses the field. A member unknownN (N is its byte offset) has no evidence for a name yet.
#include "game/actor.hpp"
#include "game/method_table.hpp"
#include "game/player_attack.hpp"
#include "game/property_parser.hpp"
// The method table (lbl_802C2830) is linked from the retail data section.
#pragma interface

class CCreature;
class CPlayerObject;

extern "C" {
ActorRef* __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(ActorRef*, const ActorRef*);  // operator=
float x_frand__Fff(float low, float high);
float x_1oversqrt__Ff(float);
float x_atan2__Fff(float, float);
float x_acos__Ff(float);
float x_cos__Ff(float);
float x_MinAngleDiff__Fff(float, float);
float x_ModAngle2__Ff(float);
int x_rand2__Fii(int low, int high);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
const float& maxFloat(const float& a, const float& b) __asm__("max__H1Zf_5x_stdRCX01T1_RCX01");
const float& minFloat(const float& a, const float& b) __asm__("fn_0x8022DBB4");

// Functions of CLevel and CActor that the shared classes do not have yet
CActor* Player__6CLevelCFi(const CLevel*, int number);
CActor* Camera__6CLevelCFi(const CLevel*, int number);
void SpawnActor__6CLevelFP6CActorP6CActor(CLevel*, CActor* actor, CActor* parent);
const vector3& YAxis__6CLevelFv();
int FindClosestBlockingCollisionFromSphere__6CLevelCFR10CCollisionPC6CActoriRC7vector3RC7vector3f(
    const CLevel*, CCollision&, const CActor*, int kinds, const vector3& start, const vector3& movement, float radius);
void SetHealth__6CActorFfii(CActor*, int, int, float);
void SetMaxDrawDistance__6CActorFf(CActor*, float distance);  // sets m_maximumDrawDistance
}

// A time or a distance, picked at random around a base value. Negative: no limit. INFERRED: the name.
struct CRandomRange {
    float Pick() const {
        float value = m_base;
        if (value > 0.0f && m_variation > 0.0f) {
            value += x_frand__Fff(-m_variation, m_variation);
            value = maxFloat(value, 0.01f);
        }
        return value;
    }
    bool IsUnlimited() const { return m_base < 0.0f; }

    float m_base;
    float m_variation;
};

// An ActorRef that a class owns: the library links and unlinks it. INFERRED: the name.
class CLinkedRef : public ActorRef {
public:
    CLinkedRef() __asm__("__t8safe_ptr1Z6CActor");
    ~CLinkedRef();
    CActor* GetTarget() const __asm__("get__17safe_ptrCFv");
};

// An animation that is played over the one of the mode
class CSimpleAnimation {
public:
    CSimpleAnimation() __asm__("__ct__16CSimpleAnimationFv");
    ~CSimpleAnimation();
    int Update(vector3& movement, quaternion& turn, float time) __asm__("sym_CSimpleAnimation_Update");
    bool IsSetup() const { return m_mesh != 0; }

    int m_mesh;  // 0
    int unknown4[24];
};

// Work that the level does when there is time (AddExpensiveTask)
class CSimpleTask {
public:
    CSimpleTask(const void* owner);

    int unknown0[3];
    int m_isDone;  // 12
    // 16: the virtual functions
    virtual ~CSimpleTask();
    virtual void Begin();
    virtual void Restart();
    virtual void End();
    virtual void Update(float time);
};
// Moves a sphere between two points that belong to actors, and keeps what it hits
class CCollisionTestTask : public CSimpleTask {
public:
    CCollisionTestTask() __asm__("__ct__18CCollisionTestTaskFv");
    void Set(CLevel* level, CActor* from, const vector3& start, CActor* to, const vector3& end, float radius, int kinds)
        __asm__("Set__18CCollisionTestTaskFP6CLevelP6CActorRC7vector3P6CActorRC7vector3fi");
    virtual void Update(float time);

    char unknown20[64];
    CCollision m_collision;  // 84
    int m_hasHit;            // 188
    int m_kinds;             // 192
};

// INFERRED: the name
struct CCountdown {
    void Start(float time) {
        m_left = maxFloat(time, 0.0f);
        m_hasExpired = 0;
    }

    float m_left;
    int m_hasExpired;
};

// The part of the current animation that moves the creature. CActor holds it as m_motion.
class CActorMotion {
public:
    int unknown0;
    int m_flags;             // 4: 0x20 swims, 0x80 flies
    float m_movingSpeed;     // 8: MovingSpeed
    int unknown12[2];
    float unknown20;
    float m_pitchingSpeed;   // 24: PitchingSpeed
    float m_turningSpeed;    // 28: TurningSpeed
    int unknown32;
    float unknown36;
    float unknown40;
    int unknown44;
    float m_attackHeight;    // 48
    float m_attackReach;     // 52
};

// What the actor touches. CGroundInfo with the other actor. INFERRED: the name
class CTouchedGround : public CGroundInfo {
public:
    ActorRef m_actor;  // 52
};

// A list of animations by number
class CSimpleAnimations {
public:
    CSimpleAnimations();
    ~CSimpleAnimations();
    void Reserve(int count);
    void Add(int number, const char* fileName);
    CSimpleAnimation* Start(int number, CSimpleAnimation& animation, float speed, Anim::ePlayMode playMode);

    int unknown0[8];
};
class CCreatureAnimationOverlays {
public:
    enum IdType { kNoOverlay };
    struct CPlayListItem {
        int m_animation;
        float m_speed;
        int m_flags;
    };

    CCreatureAnimationOverlays();
    ~CCreatureAnimationOverlays();
    CSimpleAnimation* Start(CSimpleAnimation& animation, IdType overlay, float speed, Anim::ePlayMode playMode);

    OwnedPtr<CSimpleAnimations> m_animations;  // 0: loaded by the first Start
};

// On the PS2, CGeneralAi has the three targets and stands between CActor and CCreature. On the GameCube the constructor of
// CCreature makes the targets as its last members and its destructor never sets a method table of CGeneralAi, so CCreature
// has the functions of CGeneralAi here. Their symbols keep the names of the PS2.
class CGeneralAi {
public:
    class CTarget {
    public:
        CTarget();
        // The compiler would copy the reference word by word; the game links it to its actor again.
        CTarget& operator=(const CTarget& other) {
            m_kind = other.m_kind;
            __as__t8safe_ptr1Z6CActorRCt8safe_ptr1Z6CActor(&m_actor, &other.m_actor);
            m_point = other.m_point;
            return *this;
        }
        const vector3& Position() const;
        void Set(const vector3& point);
        void fn_801D3518(CActor* actor);  // Set(CActor*)
        // The actor to follow, or 0
        CActor* Actor() const { return m_kind == 1 ? m_actor() : 0; }

        int m_kind;        // 0: 1 for an actor
        CLinkedRef m_actor;  // 4
        vector3 m_point;     // 16
    };
};

class CCreature : public CActor {
public:
    typedef CGeneralAi::CTarget CTarget;

    // The settings that the code tests. INFERRED: the names
    enum CreatureSetting {
        kStaysAtHome = 8,
        kHasFixedNudges = 32
    };

    // How far it may go from its start. The class names of these two are in the symbols of their property tables.
    struct CCreatureLeash {
        CCreatureLeash()
            : m_distance(0.0f), m_distanceIncrease(0.0f), m_patrolDistance(0.0f), m_patrolDistanceIncrease(0.0f), m_patrolHeight(0.0f),
              m_patrolHeightIncrease(0.0f), m_usesRegion(0), m_region(0) {}

        float m_distance;                // 0: property "led"
        float m_distanceIncrease;        // 4: property "ledi"
        float m_patrolDistance;          // 8: property "pad"
        float m_patrolDistanceIncrease;  // 12: property "padi"
        float m_patrolHeight;            // 16: property "pahd"
        float m_patrolHeightIncrease;    // 20: property "pahdi"
        int m_usesRegion;                // 24: property "lear"
        CRegion* m_region;               // 28: Begin
    };
    struct CTimings {
        CTimings();

        CRandomRange m_idle;          // 0: property "cit"
        CRandomRange m_patrol;        // 8: property "cpt"
        CRandomRange m_alert;         // 16: property "calt"
        CRandomRange m_approach;      // 24: property "capt"
        CRandomRange m_evade;         // 32: property "cevt"
        CRandomRange m_flank;         // 40: property "cflt"
        CRandomRange m_attack;        // 48: property "catt"
        CRandomRange m_stunned;       // 56: property "cstt"
        CRandomRange m_recover;       // 64: property "crct"
        CRandomRange m_taunt;         // 72: property "ctat"
        CRandomRange m_retreat;       // 80: property "crtt"
        CRandomRange m_ignorePlayer;  // 88: property "cipt"
    };
    // INFERRED: the name, from the property names "vva" and "vvai"
    struct CViewAngle {
        CViewAngle() : m_angle(0.0f), m_increase(0.0f) {}

        float m_angle;     // 0: property "vva"
        float m_increase;  // 4: property "vvai"
    };

    CCreature(const char* name, const char* className, const char* geometryFileName);

    // Overrides of CActor
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                       // 1: fn_801CC970
    virtual void Update(float time);                                                 // 2
    virtual void UpdateMode(float time);                                             // 3
    virtual void HandleRootTranslate(const vector3& translation);                    // 4
    virtual void Render();                                                           // 5
    virtual const matrix4& RenderMatrix(matrix4& matrix) const;                      // 6
    virtual void HandleChangeInUpdateStatus(int isUpdated);                          // 16
    virtual int CanCrossNavigationLink(const CNavLink& link, int step) const;        // 29
    virtual void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);  // 33
    virtual int HandleCollisionFromActor(CActor& other, const CCollision& collision);  // 34
    virtual void HandleEntryIntoRegion(CRegion& region);                             // 36
    virtual int HandleFailedStep(int tries, const CCollision& collision, vector3& movement);  // 40
    virtual int ParseProperty(CTextFileParser& parser);                              // 46
    virtual void HandleBeingRemovedFromLevel();                                      // 48
    virtual void Setup();                                                            // 49
    virtual void Begin();                                                            // 50
    virtual void HandleAllResourcesLoaded(CGeometry* geometry);                      // 53
    virtual void HandleDamage(CDamageInfo& damage, int option);                      // 59
    virtual void HandleDeath();                                                      // 60
    virtual const CActorModeInfo* ModeTable() const;                                 // 74
    virtual const CActorModeInfoList* ModeHierarchy() const;                         // 75
    virtual int SetMode(int id);                                                     // 76
    virtual int PlayAnyModeAnimation();                                              // 85
    virtual ~CCreature() = 0;                                                        // 91: pure in the retail method table

    // Slots 98 to 211
    virtual void DoInfrequentUpdate();                                               // 98
    virtual int BounceAndDamagePlayerOnCollision() const;                            // 99
    virtual int EnterIdleOrNextBestMode();                                           // 100
    virtual int EnterPatrolOrNextBestMode();                                         // 101
    virtual int EnterAlertOrNextBestMode();                                          // 102
    virtual int EnterApproachOrNextBestMode();                                       // 103
    virtual int EnterEvadeOrNextBestMode();                                          // 104
    virtual int EnterFlankOrNextBestMode();                                          // 105
    virtual int EnterAttackOrNextBestMode();                                         // 106
    virtual int EnterStunnedOrNextBestMode();                                        // 107
    virtual int EnterRecoverOrNextBestMode();                                        // 108
    virtual int EnterTauntOrNextBestMode();                                          // 109
    virtual int EnterRetreatOrNextBestMode();                                        // 110
    virtual int EnterReturnOrNextBestMode();                                         // 111
    virtual void HandleAttackFromPlayer(CPlayerObject& player, CPlayerAttack::PlayerAttackType attack, float& damage);  // 112
    virtual void HandleBeingHurt();                                                  // 113
    virtual void HandleCollisionWithPlayer(CActor& player, const CCollision& collision);  // 114
    virtual void EnterModeAfterCollisionWithPlayer(CActor& player);                  // 115
    virtual void TurnOnCollisionWithPlayer();                                        // 116
    virtual void TurnOffCollisionWithPlayer(float time);                             // 117
    virtual void DetectAndTargetPlayer();                                            // 118
    virtual void DetectPlayerAttack();                                               // 119
    virtual int DetectPlayer();                                                      // 120
    virtual void TargetPlayer(CActor* player);                                       // 121
    virtual int TurnTowardsTarget(float time);                                       // 122
    virtual void CopyStateFrom(const CCreature& other);                              // 123
    virtual float MovingSpeed() const;                                               // 124
    virtual float TurningSpeed() const;                                              // 125
    virtual int DoIdle();                                                            // 126
    virtual int DoPatrol();                                                          // 127
    virtual int DoApproach();                                                        // 128
    virtual int DoEvade();                                                           // 129
    virtual int DoFlank();                                                           // 130
    virtual int DoAlert();                                                           // 131
    virtual int DoAttack();                                                          // 132
    virtual int DoStunned();                                                         // 133
    virtual int DoStunFar();                                                         // 134
    virtual int DoStunHigh();                                                        // 135
    virtual int DoStunFury();                                                        // 136
    virtual int DoRecover();                                                         // 137
    virtual int DoTaunt();                                                           // 138
    virtual int DoRetreat();                                                         // 139
    virtual int DoReturn();                                                          // 140
    virtual int DoDie();                                                             // 141
    virtual int IsOutsideLeashRange() const;                                         // 142
    virtual int IsOutsideLeashRange(const vector3& position) const;                  // 143
    virtual int TargetIsWithinAttackRange(float factor) const;                       // 144
    virtual int IgnoresTargetOutsideLeashRange(const CActor& target) const;          // 145
    virtual int MovesTowardsTargetDuringAttack() const;                              // 146
    virtual void PickNewPatrolTarget(const vector3* point);                          // 147
    virtual void PickNewRetreatTarget(const vector3* point);                         // 148
    virtual void HandleEndOfAnimationOverlay();                                      // 149
    virtual void fn_801CD88C();                                                      // 150: ends the list of overlays
    virtual int ChooseEvadeAnimationOverlay();                                       // 151
    virtual int ChooseFlankAnimationOverlay();                                       // 152
    virtual int ChooseApproachAnimationOverlay();                                    // 153
    virtual int ShouldIgnoreObstacleHandling() const;                                // 154
    virtual int IsAbleToLeaveStunModeToEnter(int mode) const;                        // 155
    virtual void EnterIdleMode();                                                    // 156
    virtual void AdvanceIdleMode(float time);                                        // 157
    virtual void ExitIdleMode();                                                     // 158
    virtual void EnterAlertMode();                                                   // 159
    virtual void AdvanceAlertMode(float time);                                       // 160
    virtual void ExitAlertMode();                                                    // 161
    virtual void EnterPatrolMode();                                                  // 162
    virtual void AdvancePatrolMode(float time);                                      // 163
    virtual void ExitPatrolMode();                                                   // 164
    virtual void EnterApproachMode();                                                // 165
    virtual void AdvanceApproachMode(float time);                                    // 166
    virtual void ExitApproachMode();                                                 // 167
    virtual void EnterAttackMode();                                                  // 168
    virtual void AdvanceAttackMode(float time);                                      // 169
    virtual void ExitAttackMode();                                                   // 170
    virtual void EnterEvadeMode();                                                   // 171
    virtual void AdvanceEvadeMode(float time);                                       // 172
    virtual void ExitEvadeMode();                                                    // 173
    virtual void EnterFlankMode();                                                   // 174
    virtual void AdvanceFlankMode(float time);                                       // 175
    virtual void ExitFlankMode();                                                    // 176
    virtual void EnterStunnedMode();                                                 // 177
    virtual void AdvanceStunnedMode(float time);                                     // 178
    virtual void fn_801CEBB8();                                                      // 179: leaves the mode Stunned
    virtual void EnterStunFarMode();                                                 // 180
    virtual void AdvanceStunFarMode(float time);                                     // 181
    virtual void ExitStunFarMode();                                                  // 182
    virtual void EnterStunHighMode();                                                // 183
    virtual void AdvanceStunHighMode(float time);                                    // 184
    virtual void ExitStunHighMode();                                                 // 185
    virtual void EnterStunFuryMode();                                                // 186
    virtual void AdvanceStunFuryMode(float time);                                    // 187
    virtual void ExitStunFuryMode();                                                 // 188
    virtual void EnterRecoverMode();                                                 // 189
    virtual void AdvanceRecoverMode(float time);                                     // 190
    virtual void ExitRecoverMode();                                                  // 191
    virtual void EnterTauntMode();                                                   // 192
    virtual void AdvanceTauntMode(float time);                                       // 193
    virtual void ExitTauntMode();                                                    // 194
    virtual void EnterRetreatMode();                                                 // 195
    virtual void AdvanceRetreatMode(float time);                                     // 196
    virtual void ExitRetreatMode();                                                  // 197
    virtual void EnterReturnMode();                                                  // 198
    virtual void AdvanceReturnMode(float time);                                      // 199
    virtual void ExitReturnMode();                                                   // 200
    virtual void EnterDieMode();                                                     // 201
    virtual void AdvanceDieMode(float time);                                         // 202
    virtual void ExitDieMode();                                                      // 203
    virtual void EnterTumbleMode();                                                  // 204
    virtual void AdvanceTumbleMode(float time);                                      // 205
    virtual void ExitTumbleMode();                                                   // 206
    virtual void EnterTurnAwayFromObstacleMode();                                    // 207
    virtual void AdvanceTurnAwayFromObstacleMode(float time);                        // 208
    virtual void ExitTurnAwayFromObstacleMode();                                     // 209
    virtual void HandleCreatureSpawn(CCreature* creature);                           // 210
    virtual int IgnoreDeath(CPlayerAttack::PlayerAttackType attack) const;           // 211

    // The functions of CGeneralAi
    int HasReachedMoveTarget(float range) const;
    void SetTargets(const vector3& point);
    void SetTargets(CActor* actor);
    void ResetTargets();

    int fn_801CD7E8();    // INFERRED: is there a player, at a height that it can reach?
    float fn_801CC9C4() const;  // m_bodyScale
    float fn_801C7760();
    void Initialize();                    // fn_801C35DC. INFERRED: the name
    void HandleEntryIntoWater();
    void UpdateOutsideOfLeashBehavior(float time);
    void HandleTooCloseToGround(CActor& other, const CCollision& collision);
    void HandleObstacle(CActor& other, const CCollision& collision);
    void HandleCliffAhead(const vector3& direction, const vector3& way);
    int fn_801C9B84() const;              // does it take notice of cliffs now?
    int fn_801C9C04(const vector3& direction, int, int, const CCollision* collision, vector3* normal) const;  // is there no ground in this direction?
    int FindBestDirectionToMove(vector3& direction) const;
    void PlayerBounceOffOfHeadEffect(CActor& player);
    void CommonStunSetup();
    int TurnTowardsPlayer(float time);
    void fn_801C75D8();                   // chooses the point to walk to: the target, or the next node of a path to it
    void StopAnimationOverlay();
    void SetAnimationOverlayPlayListBegin(const CCreatureAnimationOverlays::CPlayListItem* item);
    int PlayAnimationOverlay(CCreatureAnimationOverlays::IdType overlay, float speed, Anim::ePlayMode playMode);
    void RampUpMovementMultiplier(float time);
    static unsigned char MakeNextInfrequentUpdateMask();
    int fn_801CF9AC(float distance) const;  // is it near its start?
    void SetOriginatingActorId(int id);
    int OriginatingActorId() const;       // the symbol Next__6CActorCFv
    void fn_801CE08C(const vector3& point);  // goes to a point
    CActor* fn_801CF880() const;          // unknown1196
    void fn_801CF8A4(CActor* actor);
    int MoveTowardsTarget(float time);
    int PitchTowardsTarget(float time);
    float PitchingSpeed() const;
    void FlankTarget();
    int IsOutsidePatrolRange(const vector3& position) const;
    int IgnoreThisTarget(const CActor& target) const;
    int CliffCheckSphereCast(const vector3& direction, float distance, float height, float depth, float radius) const;
    void BounceThisAndPlayer(CActor& player);
    void BounceAndDamage(CActor& player);
    void ApplyTouchDamageToPlayer(CActor& player, int option);
    float NudgeBackMultiplier(CPlayerAttack::PlayerAttackType attack) const;
    float NudgeUpMultiplier(CPlayerAttack::PlayerAttackType attack) const;
    void SetAnimationOverlayPlayListNext(const CCreatureAnimationOverlays::CPlayListItem* item);
    int NumberOfReincarnationsLeft() const;
    void SetNumberOfReincarnationsLeft(int count);
    void GetLeashAndPatrolPropertiesFrom(const CCreature& other);  // fn_801CF6F0

    // The functions of the mode table: each runs the virtual function of its mode
    static void EnterIdle(CActor& actor);
    static void AdvanceIdle(CActor& actor, float time);
    static void ExitIdle(CActor& actor);
    static void EnterAlert(CActor& actor);
    static void AdvanceAlert(CActor& actor, float time);
    static void ExitAlert(CActor& actor);
    static void EnterPatrol(CActor& actor);
    static void AdvancePatrol(CActor& actor, float time);
    static void ExitPatrol(CActor& actor);
    static void EnterApproach(CActor& actor);
    static void AdvanceApproach(CActor& actor, float time);
    static void ExitApproach(CActor& actor);
    static void EnterAttack(CActor& actor);
    static void AdvanceAttack(CActor& actor, float time);
    static void ExitAttack(CActor& actor);
    static void EnterFlank(CActor& actor);
    static void AdvanceFlank(CActor& actor, float time);
    static void ExitFlank(CActor& actor);
    static void EnterEvade(CActor& actor);
    static void AdvanceEvade(CActor& actor, float time);
    static void ExitEvade(CActor& actor);
    static void EnterStunned(CActor& actor);
    static void AdvanceStunned(CActor& actor, float time);
    static void ExitStunned(CActor& actor);
    static void EnterStunFar(CActor& actor);
    static void AdvanceStunFar(CActor& actor, float time);
    static void ExitStunFar(CActor& actor);
    static void EnterStunHigh(CActor& actor);
    static void AdvanceStunHigh(CActor& actor, float time);
    static void ExitStunHigh(CActor& actor);
    static void EnterStunFury(CActor& actor);
    static void AdvanceStunFury(CActor& actor, float time);
    static void ExitStunFury(CActor& actor);
    static void EnterRecover(CActor& actor);
    static void AdvanceRecover(CActor& actor, float time);
    static void ExitRecover(CActor& actor);
    static void EnterTaunt(CActor& actor);
    static void AdvanceTaunt(CActor& actor, float time);
    static void ExitTaunt(CActor& actor);
    static void EnterRetreat(CActor& actor);
    static void AdvanceRetreat(CActor& actor, float time);
    static void ExitRetreat(CActor& actor);
    static void EnterReturn(CActor& actor);
    static void AdvanceReturn(CActor& actor, float time);
    static void ExitReturn(CActor& actor);
    static void EnterDie(CActor& actor);
    static void AdvanceDie(CActor& actor, float time);
    static void ExitDie(CActor& actor);
    static void EnterTurnAwayFromObstacle(CActor& actor);
    static void AdvanceTurnAwayFromObstacle(CActor& actor, float time);
    static void ExitTurnAwayFromObstacle(CActor& actor);
    // The tasks of the modes
    static int fn_801CCAB4(CActor& actor);  // DetectAndTargetPlayer
    static int fn_801CCB04(CActor& actor);  // DetectPlayerAttack
    static int CheckPatrolTarget(CActor& actor);
    static int CheckRetreatTarget(CActor& actor);

    static const CActorModeInfo m_ModeTable[];
    static const CActorModeInfoList m_ModeHierarchy;

    // Inline functions. INFERRED: the names.
    const vector3& Position() const { return m_position; }
    CActorMotion* Motion() const { return static_cast<CActorMotion*>(m_motion); }
    void StartCountdown(float time) {
        m_countdown.m_left = maxFloat(time, 0.0f);
        m_countdown.m_hasExpired = 0;
    }
    int ModeId() const { return m_mode.Get() ? m_mode->m_current : 0; }
    float ModeTime() const { return m_mode.Get() ? m_mode->m_time : 0.0f; }
    bool MotionHas(int flags) const {
        bool has = true;
        if (!(Motion()->m_flags & flags)) has = false;
        return has;
    }
    // A bit of the property "cf"
    bool HasCreatureSetting(int setting) const {
        bool has = true;
        if (!(m_creatureSettings & setting)) has = false;
        return has;
    }
    bool IsInAir() const { return m_isInAir; }
    bool CanAttack() const { return m_canAttack; }
    bool CanFlank() const { return m_canFlank; }
    bool HasFixedNudges() const {
        bool has = true;
        if (!(m_creatureSettings & kHasFixedNudges)) has = false;
        return has;
    }
    bool IsInWater() const { return m_isInWater; }
    bool MovesVertically() const {
        bool moves = false;
        if (m_motion && MotionHas(0xA0)) moves = true;
        return moves;
    }

    // 616: the modes that the creature has (Setup), and its state
    unsigned unknown616 : 12;
    unsigned m_canTurnAwayFromObstacle : 1;  // mode 18
    unsigned m_movesOnlyAhead : 1;           // 0x40000
    unsigned m_isInAir : 1;                  // 0x20000
    unsigned m_isInWater : 1;                // 0x10000
    unsigned unknown616_8000 : 1;
    unsigned unknown616_4000 : 1;
    unsigned m_canRetreat : 1;               // mode 14
    unsigned m_canTaunt : 1;                 // mode 13
    unsigned m_canRecover : 1;               // mode 12
    unsigned m_canStunHigh : 1;              // mode 10
    unsigned m_canStunFar : 1;               // mode 9
    unsigned m_canBeStunned : 1;             // mode 8
    unsigned m_canAttack : 1;                // mode 5
    unsigned m_canAlert : 1;                 // mode 3
    unsigned m_canFlank : 1;                 // mode 7
    unsigned m_canEvade : 1;                 // mode 6
    unsigned m_canApproach : 1;              // mode 4
    unsigned m_canPatrol : 1;                // mode 2
    unsigned unknown616_2 : 1;
    unsigned m_canIdle : 1;                  // mode 1
    int m_creatureSettings;                  // 620: property "cf"; CreatureSetting
    float unknown624;                        // property "cadt"
    float m_movingSpeedIncrease;             // 628: property "cmsi"
    float m_turningSpeedIncrease;            // 632: property "ctui"
    float m_pitchingSpeedIncrease;           // 636: property "cpsi"
    CViewAngle m_viewAngle;                  // 640
    CCreatureLeash m_leash;                  // 648
    CTimings m_times;                        // 680
    float unknown776;
    float unknown780;                        // property "cfapyo"
    int m_reincarnationsLeft;                // 784: property "creic"
    float m_playerBounceBack;                // 788: property "cpbb"
    float m_playerBounceUp;                  // 792: property "cpbu"
    float m_playerBounceBackScale;           // 796
    float m_playerBounceUpScale;             // 800
    float m_bounceBack;                      // 804: property "ccbb"
    float m_bounceUp;                        // 808: property "ccbu"
    float m_approachRampUpTime;              // 812: property "carut"
    float m_attackRampUpTime;                // 816: property "catut"
    int m_evadedAttacks;                     // 820: property "cevat"; one bit for each kind, 0 for all
    int unknown824;
    int unknown828;
    float m_touchDamage;                     // 832: property "ctpd"
    float m_touchInterval;                   // 836: property "ctst"
    float m_touchTimer;                      // 840
    float m_lifeTime;                        // 844
    float m_lostTime;                        // 848: UpdateOutsideOfLeashBehavior; negative when it does not count
    float m_fallTime;                        // 852: the same
    float unknown856;                        // property "cmup"
    float unknown860;                        // property "cmdp"
    float m_approachDistance;                // 864: property "capd"
    float m_approachHeight;                  // 868: property "caph"
    float m_evadeDistance;                   // 872: property "cevd"
    float m_flankDistance;                   // 876: property "cfld"
    float m_flankProbability;                // 880: property "cflp"
    float m_evadeProbability;                // 884: property "cevp"
    float m_retreatDistance;                 // 888: property "crd"
    float m_retreatDistanceVariation;        // 892: property "crdv"
    float m_pickedRetreatDistance;           // 896
    float m_speedMultiplier;                 // 900
    float m_movementScale;                   // 904: MoveTowardsTarget
    float m_turningScale;                    // 908: TurnTowardsTarget
    int m_seenAttack;                        // 912: number of the last attack of the player that it reacted to
    int m_damageKind;                        // 916
    float unknown920;                        // property "cccdd"
    float unknown924;
    float unknown928;
    int m_lastSkinFrame;                     // 932: HandleAllResourcesLoaded
    float m_skinTime;                        // 936: negative when it does not count
    unsigned char m_showsSkinFrames;         // 940
    unsigned char m_isDying;                 // 941
    unsigned char unknown942;
    unsigned char m_collidesWithPlayer;      // 943
    unsigned char unknown944;
    unsigned char unknown945;
    unsigned char m_reportsFailedSteps;      // 946
    unsigned char m_hasFixedNudges;          // 947
    int unknown948;
    unsigned char m_hasLookPoint;            // 952
    vector3 m_lookPoint;                     // 956
    unsigned char m_infrequentUpdateFrame;   // 968: MakeNextInfrequentUpdateMask
    float m_damageMultipliers[11];           // 972: properties "pdm..."; by PlayerAttackType
    float m_nudgeBackMultipliers[11];        // 1016: properties "cnb_..."
    float m_nudgeUpMultipliers[11];          // 1060: properties "cnu_..."
    float m_nudgeScale;                      // 1104
    float m_nudgeScaleRate;                  // 1108
    float m_movementMultiplier;              // 1112: RampUpMovementMultiplier
    float m_movementMultiplierRate;          // 1116
    float m_respawnTime;                     // 1120: property "cmrt"
    float m_savedAnimationMultiplier;        // 1124
    float m_savedGravity;                    // 1128
    float m_savedElasticity;                 // 1132
    float unknown1136;
    int m_stunCount;                         // 1140
    int m_copyNumber;                        // 1144: HandleCreatureSpawn
    int m_originatingActorId;                // 1148: SetOriginatingActorId
    float m_obstacleDistance;                // 1152: property "coad"
    float m_obstacleRadius;                  // 1156: property "coar"
    float m_obstacleOffset;                  // 1160: property "coao"
    float m_groundOffset;                    // 1164: property "cogo"
    vector3 unknown1168;
    vector3 unknown1180;
    float unknown1192;
    CLinkedRef unknown1196;
    OwnedPtr<CCollisionTestTask> m_obstacleTask;  // 1208: looks ahead
    OwnedPtr<CCollisionTestTask> m_groundTask;    // 1212: looks down
    OwnedPtr<CSimpleAnimation> m_overlay;    // 1216
    const CCreatureAnimationOverlays::CPlayListItem* m_firstOverlay;  // 1220: SetAnimationOverlayPlayListBegin
    const CCreatureAnimationOverlays::CPlayListItem* m_nextOverlay;   // 1224: SetAnimationOverlayPlayListNext
    vector3 unknown1228;
    int m_canBeStunnedFar;                   // 1240: property "ccbsf"
    int m_canBeStunnedHigh;                  // 1244: property "ccbsh"
    vector3 m_pathPoint;                     // 1248
    int m_node;                              // 1260
    int m_lastNode;                          // 1264
    int m_path[4];                           // 1268
    float unknown1284;
    float unknown1288;                       // property "pbmys"
    int m_lastAttack;                        // 1292
    float m_increaseScale;                   // 1296: how much of the "increase" properties counts
    CCountdown m_countdown;                  // 1300: of the current mode
    float m_ignorePlayerTimeLeft;            // 1308: IgnoreThisTarget
    CTarget m_enemy;                         // 1312: the actor that it wants to attack
    CTarget m_moveTarget;                    // 1340: MoveTowardsTarget, HasReachedMoveTarget
    CTarget m_turnTarget;                    // 1368: TurnTowardsTarget
    int unknown1396;                         // never used: the alignment of the class
};


// The layout, checked by the compiler
#ifdef TARGET_GC
#define CREATURE_OFFSET(member, offset) \
    typedef char CCreature_##member##_is_at_##offset[(unsigned int)&reinterpret_cast<CCreature*>(0)->member == offset ? 1 : -1]
typedef char CCreature_has_1400_bytes[sizeof(CCreature) == 1400 ? 1 : -1];
CREATURE_OFFSET(m_creatureSettings, 620);
CREATURE_OFFSET(m_leash, 648);
CREATURE_OFFSET(m_times, 680);
CREATURE_OFFSET(m_reincarnationsLeft, 784);
CREATURE_OFFSET(m_touchDamage, 832);
CREATURE_OFFSET(m_retreatDistance, 888);
CREATURE_OFFSET(m_skinTime, 936);
CREATURE_OFFSET(m_hasFixedNudges, 947);
CREATURE_OFFSET(m_lookPoint, 956);
CREATURE_OFFSET(m_damageMultipliers, 972);
CREATURE_OFFSET(m_respawnTime, 1120);
CREATURE_OFFSET(m_obstacleDistance, 1152);
CREATURE_OFFSET(m_overlay, 1216);
CREATURE_OFFSET(m_lastAttack, 1292);
CREATURE_OFFSET(m_enemy, 1312);
CREATURE_OFFSET(m_turnTarget, 1368);
#undef CREATURE_OFFSET
typedef char CTouchedGround_actor_is_at_52[(unsigned int)&reinterpret_cast<CTouchedGround*>(0)->m_actor == 52 ? 1 : -1];
#endif

#endif
