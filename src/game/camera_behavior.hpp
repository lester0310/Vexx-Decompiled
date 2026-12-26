#ifndef GAME_CAMERA_BEHAVIOR_HPP
#define GAME_CAMERA_BEHAVIOR_HPP
// CCameraBehavior: steers a camera
// Class and function names are from the PS2 build; the virtual functions stand in the order of the method table. INFERRED: the names of the
// fields; a member called unknownN (N is its byte offset) has no evidence for a name yet.
// CameraBehavior.cpp writes the method table.
#pragma interface
#include "game/third_person_camera.hpp"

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
    virtual ~CCameraBehavior();                                   // 91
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

    float Weight() const;
    // The countdown to turn on again runs or starts soon.
    bool IsWaiting() const;
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "camera_behavior_inlines"
inline float CCameraBehavior::Weight() const { return Strength() * m_weight; }
inline bool CCameraBehavior::IsWaiting() const { return m_startsCountdown || m_countdown > 0.0f; }
inline CCameraBehavior::~CCameraBehavior() {}
#pragma interface

#endif
