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

extern "C" {
float x_atan2__Fff(float, float);
int GetProperty__15CTextFileParserFPvPC9CProperty(CTextFileParser* parser, void* object, const void* properties);
}

// Functions that the vector class of the camera files has. INFERRED: the names.
inline float Heading(const vector3& v) { return x_atan2__Fff(v.x, v.z); }
inline void SetAll(vector3& v, float value) { v.x = v.y = v.z = value; }
inline void RotateY(vector3& v, float sine, float cosine) {
    float oldX = v.x, oldZ = v.z;
    v.x = cosine * oldX + sine * oldZ;
    v.z = cosine * oldZ - sine * oldX;
}

// Scales to a given length; a zero vector stays zero.
inline vector3& SetLength(vector3& v, float length) {
    float current = v.Length();
    float scale = current > 0.0f ? length / current : 0.0f;
    return v *= scale;
}

// The view of a camera. The files have their own forms of the class view.
struct CCameraView {
    float words[110];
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

    CCamera(const char* name, const char* className, const char* geometryFileName);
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
    void reserve(int size) __asm__("reserve__Q25x_std108vector_Q214CBlendedCamera19CCameraBlendedPoint_Q25x_std50allocator_Q214CBlendedCamera19CCameraBlendedPoint__FUi");
    void clear() __asm__("fn_80247214");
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

inline CBlendedCamera::ePositionPriority Priority(int number) { return static_cast<CBlendedCamera::ePositionPriority>(number); }
inline const vector3& Position(const CActor* actor) { return actor->m_position; }
inline vector3 CopyOfPosition(const CActor* actor) { return actor->m_position; }

class CThirdPersonCamera : public CBlendedCamera {
public:
    static const dynamic_cast_info_type m_dynamic_cast_info;

    ActorRef m_focusActor;            // 1784
    float m_height;                   // 1796
    vector3 m_focusPosition;          // 1800
    int m_followFlags;                // 1812
    CPortal* m_portal;                // 1816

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

    vector3 FocusActorPosition() const;
    void ResetFollowCoordinates(int now);
};

// Is the actor of this class, or of one that derives from it?
template <const CActor::dynamic_cast_info_type* Type>
inline bool IsKindOf(const CActor* actor) {
    bool result = false;
    const CActor::dynamic_cast_info_type* type = actor->dynamic_cast_info();
    const CActor::dynamic_cast_info_type* wanted = Type;
    if (wanted == type || (type && CActor::dynamic_cast_type_is_in_hierarchy(wanted, type->m_parent)))
        result = true;
    return result;
}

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
    void AddPositionToCamera(const vector3& position, CBlendedCamera::ePositionPriority priority, int, char* name);

    float Weight() const { return Strength() * m_weight; }
    // The countdown to turn on again runs or starts soon.
    bool IsWaiting() const { return m_startsCountdown || m_countdown > 0.0f; }
};

#endif
