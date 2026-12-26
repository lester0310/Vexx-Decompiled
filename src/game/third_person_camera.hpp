#ifndef GAME_THIRD_PERSON_CAMERA_HPP
#define GAME_THIRD_PERSON_CAMERA_HPP
// CThirdPersonCamera
// Class and function names are from the PS2 build; the virtual functions stand in the order of the method table. INFERRED: the names of the
// fields; a member called unknownN (N is its byte offset) has no evidence for a name yet.
// ThirdPersonCamera.cpp writes the method table.
#pragma interface
#include "game/blended_camera.hpp"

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

#endif
