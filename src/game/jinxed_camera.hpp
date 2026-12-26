#ifndef GAME_JINXED_CAMERA_HPP
#define GAME_JINXED_CAMERA_HPP
// CJinxedCamera, the camera of the game
// Class and function names are from the PS2 build; the virtual functions stand in the order of the method table. INFERRED: the names of the
// fields; a member called unknownN (N is its byte offset) has no evidence for a name yet.
// JinxedCamera.cpp writes the method table.
#pragma interface
#include "game/third_person_camera.hpp"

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
    void SetLookatYBlendOverride(float value);
    void SetDistanceBelowToBeginVerticalBlendSpeedRampUp(float distance);
    void HaltYTravel();
    bool UserMovingCamera() const;
    void PlayerLanded();
    void KeepOutOfWalls();             // INFERRED: moves out of a wall between the focus actor and the camera, in the first update
    void SetFollowUserRadius(float value);
};

#endif
