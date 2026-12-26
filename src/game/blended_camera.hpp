#ifndef GAME_BLENDED_CAMERA_HPP
#define GAME_BLENDED_CAMERA_HPP
// CBlendedCamera
// Class and function names are from the PS2 build; the virtual functions stand in the order of the method table. INFERRED: the names of the
// fields; a member called unknownN (N is its byte offset) has no evidence for a name yet.
// BlendedCamera.cpp writes the method table.
#pragma interface
#include "game/camera_class.hpp"
#include "game/camera_points.hpp"
#include "game/cosine_interpolation.hpp"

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
    vector3 LookAtPosition() const;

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

    int HasFlag(int flag) const;
    bool IsLookAtFrozen() const;
    // Only a firm wish can be ignored.
    bool Ignores(int isFirm) const;
};

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "blended_camera_inlines"
inline vector3 CBlendedCamera::LookAtPosition() const { return m_lookAt; }
inline int CBlendedCamera::HasFlag(int flag) const { return m_flags & flag; }
inline bool CBlendedCamera::IsLookAtFrozen() const {
    bool result = false;
    if ((m_flags & 1) && m_isLookAtFrozen)
        result = true;
    return result;
}
inline bool CBlendedCamera::Ignores(int isFirm) const {
    bool result = false;
    if ((m_flags & 32) && isFirm)
        result = true;
    return result;
}
#pragma interface

#endif
