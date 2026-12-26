#ifndef GAME_CAMERA_HPP
#define GAME_CAMERA_HPP
// The cameras of a level and the behaviors that steer them, on top of the shared CActor.
//
// Class and function names are from the PS2 build; the virtual functions stand in the order of the method tables. INFERRED: the names of the
// fields come from what the code does with them; a member called unknownN (N is its byte offset) has no evidence for a name yet.

// The method tables are linked from the retail data section, not emitted here.
#pragma interface

#include "game/actor.hpp"
#include "game/cosine_interpolation.hpp"

// The view of a camera. The files have their own forms of the class view.
struct CCameraView {
    float words[110];

    CCameraView() __asm__("__ct__4viewFv");
    ~CCameraView();  // __dt__4viewFv
    void SetViewport(int left, int top, int right, int bottom) __asm__("SetViewport__4viewiiii");
    void GetViewport(int& left, int& top, int& right, int& bottom) const __asm__("GetViewport__C4viewRiN31");
    void Activate() const __asm__("ENG_SetActiveView__FRC4view");
};

class CCamera : public CActor {
public:
    CCameraView m_view;                 // 616: a view
    vector3 m_shake;                    // 1056
    float m_farDistance;                // 1068
    int m_renderKind;                   // 1072: 1 through a portal, 2 mirror, 3 snapshot
    vector3 m_portalPosition;           // 1076: where the view is when it goes through a portal
    vector3 m_forward;                  // 1088
    int unknown1100;
    matrix4 m_viewToWorld;              // 1104
    matrix4 m_worldToView;              // 1168

    static dynamic_cast_info_type m_dynamic_cast_info;

    CCamera();
    CCamera(const char* name, const char* className, const char* geometryFileName);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                    // 1
    virtual void Update(float time);                                                    // 2
    virtual ~CCamera();                                                                 // 91
    virtual void RecomputeMatrices(const matrix4* parent) const;                        // 97
    void Initialize();
    void SetLookAtPoint(const vector3& point);
    void SetLookAtPoint(const vector3& position, const vector3& point);
    void AddCameraShake(float x, float y);
    void GetViewToWorldMatrix(matrix4& matrix) const;
    virtual void HandleLevelPreRender();                                                // 98
    virtual void HandleLevelPostRender();                                               // 99
    virtual void ActorCrossedPortal(CActor* actor, CPortal* portal, CActor* target);    // 100

    // The view, with a current matrix
    CCameraView* View() {
        if (m_oldParts) {
            RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
            m_oldParts = 0;
        }
        return &m_view;
    }
};

// A wanted position or look-at point of the camera
struct CCameraPoint {
    CCameraPoint(vector3 position, float weight, int priority) {
        m_position = position;
        m_weight = weight;
        m_priority = priority;
    }

    vector3 m_position; // 0
    int m_priority;     // 12
    float m_weight;     // 16
    float m_total;      // 20: weight for this update
    char m_name[12];    // 24
};

struct CCameraPoints {
    struct Allocator {
        Allocator() {}
    };
    CCameraPoints() {}
    CCameraPoints(const Allocator& allocator) __asm__("fn_802473E8");
    ~CCameraPoints();
    void reserve(int size) __asm__("reserve__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FUi");
    void clear() __asm__("clear__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__Fv");
    void push_back(const CCameraPoint& point) __asm__("push_back__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FRCQ214CBlendedCamera19CCameraBlendedPoint");
    int size() const { return m_last - m_first; }
    CCameraPoint& operator[](unsigned int i) { return m_first[i]; }
    const CCameraPoint& operator[](unsigned int i) const { return m_first[i]; }

    Allocator m_allocator;
    CCameraPoint* m_first; // 4
    CCameraPoint* m_last;  // 8
    CCameraPoint* m_end;   // 12
};

// A camera that blends the positions and look-at points that its behaviors ask for
class CBlendedCamera : public CCamera {
public:
    enum ePositionPriority { kLowestPriority };
    static dynamic_cast_info_type m_dynamic_cast_info;

    vector3 m_previousPosition;       // 1232
    vector3 m_previousLookAt;         // 1244
    vector3 m_lookAtVelocity;         // 1256
    float m_updateTime;               // 1268: length of the last update
    vector3 m_lookAtSteps[3];         // 1272: the last steps of the look-at point
    vector3 m_lastLookAt;             // 1308: before smoothing
    float m_softLookAtTime;           // 1320
    CCameraPoints m_positions;        // 1324
    CCameraPoints m_lookAts;          // 1340
    vector3 m_lookAt;                 // 1356
    int m_isLookAtFrozen;             // 1368: together with flag 1
    float m_positionWeights[3];       // 1372: by priority
    float m_lookAtWeights[3];         // 1384: by priority
    int m_hasNewPosition;             // 1396
    int m_hadNewPosition;             // 1400
    int m_hasNewLookAt;               // 1404
    int m_hadNewLookAt;               // 1408
    int m_hasForcedPosition;          // 1412
    int m_hasForcedLookAt;            // 1416
    int m_userControl;                // 1420
    int unknown1424;
    float m_yaw;                      // 1428
    CCosineInterpolation m_yawBlend;  // 1432
    CCosineInterpolation m_fovBlend;  // 1452
    float m_defaultFov;               // 1472
    int m_flags;                      // 1476
    char unknown1480[240];
    int m_controlTime;                // 1720
    vector3 m_velocity;               // 1724: of the spring
    float m_stiffness;                // 1736
    float m_damping;                  // 1740
    int unknown1744;
    vector3 m_motion;                 // 1748: of the last update
    char unknown1760[12];
    vector3 m_lastTarget;             // 1772

    CBlendedCamera(const char* name, const char* className, const char* geometryFileName);

    virtual float CurrentRoll() const;                                                  // 101
    virtual void UserTakingControlOfCamera();                                           // 102
    virtual void SetCameraPosition(vector3 position);                                   // 103

    void AddPosition(const vector3& position, float weight, ePositionPriority priority, int, char* name);
    void SetPriorityAttenuation(ePositionPriority priority, float weight);
    void AddLookAtPosition(const vector3& position, float weight, ePositionPriority priority, int, const char* name);
    void SetLookAtPriorityAttenuation(ePositionPriority priority, float weight);
    vector3 LookAtPosition() const { return m_lookAt; }

    enum eRollDirectionType { kRollLeft, kRollRight };   // INFERRED: the two names

    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                    // 1
    virtual void Update(float time);                                                    // 2
    virtual void Render();                                                              // 5
    virtual void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);  // 33
    virtual void Setup();                                                               // 49
    virtual ~CBlendedCamera();                                                          // 91

    void Initialize();
    vector3 GetNextPosition();
    vector3 GetNextLookAtPosition();
    void DoNextPosition(float time);
    void DoNextLookAtPosition(float time);
    vector3 AverageRecentLookAtMovements(const vector3& point, float time);
    void ZeroPreviousLookAtMovementsArray();
    void SetLookAtPosition(const vector3& position);
    void NormalizedScreenCoordinates(const vector3& point, float* x, float* y, float partX, float partY);
    void ClearPositions();
    void ClearLookAtPositions();
    void PutCameraInfluencersOnStandby();
    void HandleUserInducedMovementEnding();
    void SetIgnoreInfluencers(int isIgnored);
    void ToggleLockedState();
    void ApplyCurrentRoll();
    void UpdateCurrentRoll(float time);
    void SetupRoll(float angle, eRollDirectionType side, float time);
    void UpdateCurrentXFOV(float time);
    void SetupXFOVChange(float angle, float time);
    void EnableNoCameraCollisionFaceFlags();
    void DisableNoCameraCollisionFaceFlags();

    int HasFlag(int flag) const { return m_flags & flag; }
    bool IsLookAtFrozen() const {
        bool result = false;
        if ((m_flags & 1) && m_isLookAtFrozen)
            result = true;
        return result;
    }
    // Only a firm wish can be ignored.
    bool Ignores(int isFirm) const {
        bool result = false;
        if ((m_flags & 32) && isFirm)
            result = true;
        return result;
    }
};

// An x_std::safe_ptr<CActor> with its constructor and destructor, which ActorRef leaves out
struct ActorPointer : ActorRef {
    ActorPointer() __asm__("__t8safe_ptr1Z6CActor");
    ~ActorPointer() __asm__("_._t8safe_ptr1Z6CActor");
};

class CThirdPersonCamera : public CBlendedCamera {
public:
    static dynamic_cast_info_type m_dynamic_cast_info;

    ActorPointer m_focusActor;        // 1784
    float m_height;                   // 1796
    vector3 m_focusPosition;          // 1800
    int m_followFlags;                // 1812
    CPortal* m_portal;                // 1816: the focus actor is on its other side
    int m_portalState;                // 1820
    float m_stateTime;                // 1824
    float m_settleDuration;           // 1828
    float m_settleTime;               // 1832
    vector3 m_settleTo;               // 1836
    vector3 m_settleFrom;             // 1848
    float m_portalDistance;           // 1860
    float m_portalTime;               // 1864
    CActor* m_yawActor;               // 1868

    CThirdPersonCamera(const char* name, const char* className, const char* geometryFileName);

    virtual void SetFocusActor(CActor* actor, int option);                              // 104
    virtual void AddActorToKeepInView(CActor* actor, int, int, int) = 0;                // 105
    virtual void RemoveActorToKeepInView(CActor* actor) = 0;                            // 106
    virtual void RemoveAllActorsToKeepInView() = 0;                                     // 107
    virtual void SetFollowRadii(float, float, float, float) = 0;                        // 108
    virtual void SetFollowVerticalDifferenceRange(float low, float high) = 0;           // 109
    virtual void SetFollowVerticalDifferenceRangeOverride(float low, float high) = 0;   // 110
    virtual void DoResetFollowCoordinates() = 0;                                        // 111
    virtual void FocusActorJustCameBackThroughPortal();                                 // 112
    virtual void SetMicrophoneActor(CActor* actor);                                     // 113
    virtual void FollowMaintainRelativeVectorToFocusActor(vector3 direction, float, float, float);  // 114
    virtual void EndFollowMaintainRelativeVectorToFocusActor();                         // 115

    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                    // 1
    virtual void Update(float time);                                                    // 2
    virtual void Setup();                                                               // 49
    virtual ~CThirdPersonCamera();                                                      // 91
    virtual void HandlePortalCrossed(CPortal* portal, CActor* other);                   // 93
    virtual void ActorCrossedPortal(CActor* actor, CPortal* portal, CActor* target);    // 100
    virtual void UserTakingControlOfCamera();                                           // 102

    void Initialize();
    vector3 FocusActorPosition() const;
    vector3 FocusActorTrackingPosition();
    matrix4 FocusActorPortalUntransformMatrix() const;
    float InputRotationAdjust() const;
    void SetPositionWhenFocusActorThroughPortal(float time);
    void AdvancePortalSettlingState(float time);
    void SetupAdjustingForPortalSettlingState(const CActor& portal);
    void ResetFollowCoordinates(int now);
};

// The distances and speeds of the camera (20 bytes)
struct CJinxedCameraParameters {
    float unknown0, unknown4;
    float m_followDistance;             // 8: while more than one actor is kept in view
    float unknown12, unknown16;

    CJinxedCameraParameters();
};

// CJoystickHandler<CJinxedCamera, eJinxedCameraAction, int>: calls functions of the camera when buttons change (52 bytes)
class CJinxedCamera;
struct CJinxedCameraAction {
    int m_buttons;                                                  // 0
    int m_required;                                                 // 4
    int m_axis;                                                     // 8: 4 for none
    int m_valueButtons;                                             // 12
    int m_valueAxis;                                                // 16
    void (CJinxedCamera::*m_onPress)(float time, float value);      // 20
    void (CJinxedCamera::*m_onHold)(float time, float value);       // 28
    void (CJinxedCamera::*m_onRelease)(float time);                 // 36
    void (CJinxedCamera::*m_onIdle)(float time);                    // 44
    int CJinxedCamera::*m_flag;                                     // 52
    float CJinxedCamera::*m_level;                                  // 56
    int unknown60;
};
struct CJoystickNumber {
    int unknown0;
    int m_number;                       // 4
};
struct CJinxedCameraActionStatuses {
    int words[4];
    ~CJinxedCameraActionStatuses();     // x_std::vector<CActionStatus>
};
class CJinxedCameraJoystickHandler {
public:
    CJinxedCameraJoystickHandler();
    void SetActions(const CJinxedCameraAction* actions, int count);
    void Update(float time, CJinxedCamera* camera);

    int m_isStopped;                    // 0
    const CJinxedCameraAction* m_actions;   // 4
    int m_count;                        // 8
    const CJinxedCameraAction* m_oldActions;    // 12
    int m_oldCount;                     // 16
    CJinxedCameraActionStatuses m_statuses; // 20
    CJoystickNumber m_joystickNumber;   // 36
    int unknown44, unknown48;
};
class CFreeFollowCameraBehavior;
class CMiniGameCameraBehavior;

// The camera of the game (0x802B9C28)
class CJinxedCamera : public CThirdPersonCamera {
public:
    CJinxedCameraParameters m_parameters;           // 1872
    CJinxedCameraJoystickHandler m_joystickHandler; // 1892
    float m_joystickX, m_joystickY;                 // 1944: the action table fills them in
    int unknown1952;
    ActorPointer m_followBehavior;                  // 1956: CFreeFollowCameraBehavior
    ActorPointer m_miniGameBehavior;                // 1968: CMiniGameCameraBehavior
    int m_isFirstPerson;                            // 1980
    CCosineInterpolation m_firstPersonBlend;        // 1984: 1 is the view of the player
    ActorPointer m_microphoneActor;                 // 2004
    int m_wasUpdated;                               // 2016
    int unknown2020;

    static dynamic_cast_info_type m_dynamic_cast_info;
    static const CJinxedCameraAction m_CameraJoystickActions[4];

    static void* operator new(unsigned int size);
    static void operator delete(void* memory);
    CJinxedCamera(const char* name, const char* className, const char* geometryFileName);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                    // 1
    virtual void Update(float time);                                                    // 2
    virtual void Render();                                                              // 5
    virtual float BounceBack(CActor& other, const CCollision& collision);               // 44
    virtual void Setup();                                                               // 49
    virtual void Begin();                                                               // 50
    virtual void TurnOn();                                                              // 65
    virtual ~CJinxedCamera();                                                           // 91
    virtual void HandlePortalCrossed(CPortal* portal, CActor* other);                   // 93
    virtual void HandleImpendingPortalCrossing(CPortal* portal);                        // 94
    virtual void SetFocusActor(CActor* actor, int option);                              // 104
    virtual void AddActorToKeepInView(CActor* actor, int, int, int);                    // 105
    virtual void RemoveActorToKeepInView(CActor* actor);                                // 106
    virtual void RemoveAllActorsToKeepInView();                                         // 107
    virtual void SetFollowRadii(float, float, float, float);                            // 108
    virtual void SetFollowVerticalDifferenceRange(float low, float high);               // 109
    virtual void SetFollowVerticalDifferenceRangeOverride(float low, float high);       // 110
    virtual void DoResetFollowCoordinates();                                            // 111
    virtual void FocusActorJustCameBackThroughPortal();                                 // 112
    virtual void SetMicrophoneActor(CActor* actor);                                     // 113
    virtual void FollowMaintainRelativeVectorToFocusActor(vector3 direction, float, float, float);  // 114
    virtual void EndFollowMaintainRelativeVectorToFocusActor();                         // 115

    void Initialize();
    void EndBehaviors();
    CFreeFollowCameraBehavior* FollowBehavior() const;
    CMiniGameCameraBehavior* MiniGameBehavior() const;
    void HandleJoystickCameraControlAxes(float time, float value);
    void HandleCameraChaseJustStarted(float time, float value);
    void HandleCameraLockInPlace(float time, float value);
    int CanGoToFirstPerson();
    void FirstPersonOn();
    void FirstPersonOff();
    void AdvanceFirstPerson(float time);
    void UpdateMicrophone();
    void UseUnderwaterSwimCam(int isUsed);
    void SetFollowLookatYBlendOverride(float blend);
    void AddFollowAdditionalMovement(const vector3& movement);
    void fn_801AC6D0(float value);
    void SetDistanceBelowToBeginVerticalBlendSpeedRampUp(float distance);
    void HaltYTravel();
    bool UserMovingCamera() const;
    void PlayerLanded();
    void fn_801ABF44();             // INFERRED: moves out of a wall between the focus actor and the camera, in the first update
    void fn_801ACC84(float value);
};

class CCameraBehavior : public CActor {
public:
    float m_maxStrength;            // 616
    float m_timeToReachMaxStrength; // 620
    float m_timeToTurnOff;          // 624
    CCosineInterpolation m_blend;   // 628: of the strength
    float m_strength;               // 648
    float m_weight;                 // 652
    int m_affectsTarget;            // 656
    int m_updateNumber;             // 660
    int m_isShown;                  // 664
    float unknown668;
    vector3 m_lastCameraPosition;   // 672
    int m_flags;                    // 684
    int m_startsCountdown;          // 688
    float m_countdown;              // 692
    float m_turnBackOnTime;         // 696
    float m_horizontalOffset;       // 700
    float m_verticalOffset;         // 704
    int m_preventsUserControl;      // 708
    int m_hasCinematicPriority;     // 712
    int m_collidesWhileActive;      // 716

    static dynamic_cast_info_type m_dynamic_cast_info;

    CCameraBehavior(const char* name, const char* className, const char* geometryFileName);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;      // 1: dynamic_cast_info
    virtual void Update(float time);                                // 2
    virtual int ParseProperty(CTextFileParser& parser);             // 46
    virtual void Setup();                                           // 49
    virtual int HandleMessage(CActor* from, int message, const void* first, const void* second);    // 54
    virtual void End();                                             // 55
    virtual float Strength() const;                                 // 61
    virtual void TurnOn();                                          // 65
    virtual void TurnOff();                                         // 67
    virtual ~CCameraBehavior() {}                                   // 91
    virtual void HandleUserControlEnds();                           // 98
    virtual int IsInactive() const;                                 // 99
    virtual int IsTurningOff() const;                               // 100
    virtual int IsTurningOn() const;                                // 101
    virtual int IsScriptedBehavior();                               // 102

    void Initialize();
    CBlendedCamera* Camera() const;
    CThirdPersonCamera* GetThirdPersonCamera() const;
    int ShouldGenerateSuggestedPosition();
    vector3 SuggestedPosition() const;
    vector3 RotateAboutPosition(const vector3& point, const vector3& centre, const float& angle) const;
    void CameraBehaviorTurnOff();
    void UpdateStandbyState(float time);
    void PutOnStandby();
    void ClearStandbyState();
    void EnableNoCameraCollisionFaceFlags();
    void DisableNoCameraCollisionFaceFlags();
    void AddPositionToCamera(const vector3& position, CBlendedCamera::ePositionPriority priority, int, char* name);

    float Weight() const { return Strength() * m_weight; }
    // The countdown to turn on again runs or starts soon.
    bool IsWaiting() const { return m_startsCountdown || m_countdown > 0.0f; }
};

#endif
