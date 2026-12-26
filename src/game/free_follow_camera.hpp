#ifndef GAME_FREE_FOLLOW_CAMERA_HPP
#define GAME_FREE_FOLLOW_CAMERA_HPP
// CFreeFollowCameraBehavior: the behavior that keeps the camera behind the focus actor (1824 bytes). Its functions are in water_mesh_simulation
// and camera_behavior_follow, which have forms of their own.
// Class and function names are from the PS2 build. INFERRED: the names of the fields.

// The method table is linked from the retail data section, not emitted here.
#pragma interface

#include "game/camera.hpp"

class CFreeFollowCameraBehavior : public CCameraBehavior {
public:
    char unknown720[28];
    float m_userTurn;                       // 748: from the joystick
    float m_userHeight;                     // 752: from the joystick
    float unknown756;
    float m_yawSpeed;                       // 760
    char unknown764[1004];
    int unknown1768;
    float m_followDistance;                 // 1772
    int m_hasFixedHeight;                   // 1776
    vector3 unknown1780;
    vector3 m_additionalMovement;           // 1792
    float unknown1804;
    int unknown1808;
    float unknown1812;
    float unknown1816;
    int unknown1820;

    CFreeFollowCameraBehavior(const char* name, const char* className, const char* geometryFileName);
    static void* operator new(unsigned int size) __asm__("fn_80215558");
    virtual ~CFreeFollowCameraBehavior();
    virtual float DesiredYCoordinate(float height, float) const;    // 103

    int AddActorToKeepInView(CActor* actor, int, int, int);
    int RemoveActorToKeepInView(CActor* actor);
    void RemoveAllActorsToKeepInView();
    void SetControlRadii(float radius1, float radius2, float radius3, float radius4);
    void SetVerticalDifferenceRange(float below, float above);
    void SetVerticalDifferenceRangeOverride(float below, float above);
    void SetDistanceBelowToBeginVerticalBlendSpeedRampUp(float distance);
    void SetDesiredYaw(float yaw, unsigned int flags);
    void FocusActorLanded();
    void MaintainVectorRelativeToFocusActor(const vector3& direction, float, float, float);
    void MaintainLookatVectorRelativeToFocusActor(const vector3& direction);
    void HaltMaintainingRelativeVector();
    void HaltMaintainingLookatRelativeVector();
    void ZeroPreviousMovementsArray();
};

#endif
