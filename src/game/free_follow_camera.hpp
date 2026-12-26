#ifndef GAME_FREE_FOLLOW_CAMERA_HPP
#define GAME_FREE_FOLLOW_CAMERA_HPP
// CFreeFollowCameraBehavior: the behavior that keeps the camera behind the focus actor (1824 bytes). Its functions are in FreeFollowCameraBehavior.cpp.
// Class and function names are from the PS2 build. INFERRED: the names of the fields come from what the code does with them; a member called
// unknownN (N is its byte offset) has no evidence for a name yet.

// The method table is linked from the retail data section, not emitted here.
#pragma interface

#include "game/camera.hpp"
#include "game/terrain_avoidance_cone.hpp"

class CFreeFollowCameraBehavior : public CCameraBehavior {
public:
    // How the camera follows another actor than the focus
    struct ActorToFollowInfo {
        int m_isAttenuated;                     // 0: the weight depends on the distance
        int m_isKept;                           // 4: RemoveAllActorsToKeepInView does not remove it
        int unknown8;
        float m_weight;                         // 12
        vector3 m_position;                     // 16
        int m_isEnding;                         // 28: goes when the weight is 0
    };

    // CActorInfoList<CActor, CFreeFollowCameraBehavior::ActorToFollowInfo>: a list of pairs. The library has its functions.
    class CActorsToFollowList {
    public:
        struct Allocator {
            Allocator();
        };
        struct node {
            node* m_next;
        };
        struct iterator {
            iterator& operator++();
            bool operator!=(const iterator& other) const;

            node* m_position;
        };
        CActorsToFollowList(const Allocator& allocator = Allocator());
        ~CActorsToFollowList();
        static void operator delete(void* memory);
        iterator begin();
        iterator end();
        iterator erase(iterator it);
        int size() const;

    private:
        int words[5];
    };
    class CActorsToFollow : public CActorsToFollowList {
    public:
        ~CActorsToFollow();
        static CActor* Actor(const iterator& it);
        static ActorToFollowInfo* Info(const iterator& it);
        ActorToFollowInfo* Info(const CActor* actor);   // 0 when the actor is not in the list
        int Has(const CActor* actor);
        ActorToFollowInfo* Add(CActor* actor);
    };

    vector3 m_toLookAt;                     // 720: from the camera
    vector3 m_forward;                      // 732: the same without its height
    float m_lookAtDistance;                 // 744: the length of m_forward
    float m_userTurn;                       // 748: from the joystick
    float m_userHeight;                     // 752: from the joystick
    float m_lastTime;                       // 756: the length of the last update
    float m_yawSpeed;                       // 760
    float m_lastYawSpeed;                   // 764
    float m_userHeightOffset;               // 768
    float m_heightOffset;                   // 772
    int m_hasDesiredYaw;                    // 776
    float m_desiredYaw;                     // 780
    unsigned int m_yawFlags;                // 784: 1: a wall ends the turn, 2: the movement avoids walls
    vector3 m_previousMovements[10];        // 788
    char unknown908[40];
    int m_collisionCount;                   // 948: in the last movement
    vector3 m_lastMovement;                 // 952
    int unknown964;
    CCollision m_lastCollision;             // 968
    float m_lookAtBlend;                    // 1072
    float m_desiredLookAtBlend;             // 1076
    float m_lookAtBlendTime;                // 1080
    int m_keepsRelativeVector;              // 1084
    vector3 m_relativeVector;               // 1088: from the focus actor to the camera
    float m_relativeDistance;               // 1100
    float m_relativeBlend;                  // 1104
    float m_relativeTurnSpeed;              // 1108: of the user, in degrees
    float m_relativeTurn;                   // 1112
    float m_relativeHeightRange;            // 1116: of the user
    float m_relativeHeight;                 // 1120
    int m_keepsLookAtVector;                // 1124
    vector3 m_lookAtVector;                 // 1128
    float m_radius1;                        // 1140
    float m_radius2;                        // 1144
    float m_radius3;                        // 1148
    float m_radius4;                        // 1152
    float m_desiredRadius1;                 // 1156
    float m_desiredRadius2;                 // 1160
    float m_desiredRadius3;                 // 1164
    float m_desiredRadius4;                 // 1168
    float m_distanceBelow;                  // 1172
    float m_distanceAbove;                  // 1176
    float m_desiredBelow;                   // 1180
    float m_desiredAbove;                   // 1184
    float m_overrideBelow;                  // 1188: -1 for none
    float m_overrideAbove;                  // 1192: -1 for none
    float m_rampBelow;                      // 1196: the vertical blend gets faster below this difference
    float m_rampAbove;                      // 1200: and above this one
    float m_verticalBlend;                  // 1204
    float m_desiredVerticalBlend;           // 1208
    CTerrainAvoidanceCone m_cone;           // 1212
    float m_occludedTime;                   // 1652
    int m_testsFromFocus;                   // 1656: TestForOcclusion goes both ways, one after the other
    int unknown1660[4];
    vector3 m_escapeTo;                     // 1676: a place with a free view
    float m_escapeTime;                     // 1688: left
    float m_escapeDuration;                 // 1692
    vector3 m_defaultLookAt;                // 1696
    vector3 m_finalLookAt;                  // 1708
    CActorsToFollow m_followed;             // 1720
    vector3 m_pull;                         // 1740: of the followed actors
    float m_pullWeight;                     // 1752
    float m_desiredPullWeight;              // 1756
    float m_additionalRadius;               // 1760
    float m_desiredAdditionalRadius;        // 1764
    int unknown1768;                        // shows the followed actors
    float m_followDistance;                 // 1772
    int m_hasFixedHeight;                   // 1776
    vector3 unknown1780;                    // m_additionalMovement, blended
    vector3 m_additionalMovement;           // 1792
    float m_lookAtBlendOverride;            // 1804: for one update
    int unknown1808;
    float unknown1812;
    float unknown1816;                      // unknown1812, blended: a radius from the user
    int unknown1820;

    static const dynamic_cast_info_type m_dynamic_cast_info;

    CFreeFollowCameraBehavior(const char* name, const char* className, const char* geometryFileName);
    static void* operator new(unsigned int size);
    static void operator delete(void* memory);
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;                    // 1
    virtual void Update(float time);                                                    // 2
    virtual void HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response);  // 33
    virtual void Setup();                                                               // 49
    virtual void TurnOn();                                                              // 65
    virtual ~CFreeFollowCameraBehavior();                                               // 91
    virtual void HandlePortalCrossed(CPortal* portal, CActor* other);                   // 93
    virtual float DesiredYCoordinate(float height, float distance) const;               // 103

    void Initialize();
    void ZeroPreviousMovementsArray();
    void SetPosition(const vector3& position);

    // The actors that the camera keeps in view
    int AddActorToKeepInView(CActor* actor, int isAttenuated, int isKept, int);
    int RemoveActorToKeepInView(CActor* actor);
    void RemoveAllActorsToKeepInView();
    float ActorWeight(const CActor* actor);
    void UpdateActorsToKeepInViewWeights();
    void CalculateActorsToKeepInViewPull();
    void ActorsToKeepInViewDebugInfo();
    vector3 AverageNonAttenuatedActorsToFollow();
    inline void MarkActorsToBeEnded();
    inline void RemoveEndedActorsToKeepInView();
    inline void UpdateActorsToKeepInViewPositions();
    inline void BlendActorPullWeightTowardDesired();

    // Distances
    void SetControlRadii(float radius1, float radius2, float radius3, float radius4);
    void SetVerticalDifferenceRange(float below, float above);
    void SetVerticalDifferenceRangeOverride(float below, float above);
    void SetDistanceBelowToBeginVerticalBlendSpeedRampUp(float distance);
    inline float Radius1() const;
    float Radius2() const;
    float Radius3() const;
    inline float Radius4() const;
    inline void AdvanceRadii();
    inline void AdvanceVerticalDifferenceRangeExtents();
    inline void BlendAdditionalRadiusTowardsDesired();
    inline void CalculateDesiredAdditionalRadius();
    inline float DesiredDistanceFromFollowPoint(float distance) const;

    // Walls
    vector3 GetTAConeApex();
    float TAConeBaseRadius() const;
    int CalculateTerrainAvoidanceHintVector(vector3& hint, const vector3& position, float time);
    int TestForOcclusion() const;
    vector3 AdjustMovementForOccludingGeometry(const vector3 movement);
    vector3 NewBruteForceOcclusionResolution();

    // Movement
    inline const CActor* CameraFocusActor() const;
    inline void CalculateCommonDeltas();
    inline float Distance() const;              // INFERRED: the name
    vector3 PointToFollow();
    vector3 CalculateDesiredPosition(float time);
    float DesiredPositionVerticalBlendSpeed(float difference) const;
    inline void UpdatePositionVerticalBlendSpeed();
    float CalculatePosBlendFromActorCameraDistance(float distance) const;
    void DoNextPosition(float time);
    void FocusActorLanded();

    // Turns
    void SetDesiredYaw(float yaw, unsigned int flags);
    vector3 PivotPointForSpin() const;
    int TestForSpinBlocked(float angle) const;
    vector3 MovementDueToYawChange(float speed, float time);
    void UpdateYawSpeed(float time, float speed);
    int JustFinishedUserInducedSpin() const;
    void CalculateUserDesiredYOffset(float time);
    void UpdateUserRadius();                    // INFERRED: the name

    // The look-at point
    void UpdateLookatYBlend(float time);
    void SetLookatYBlendOverride(float blend);  // INFERRED: the name, from the function of CJinxedCamera that calls it
    void CalculateCurrentDefaultLookatPosition();
    inline void CalculateCurrentFinalLookatPosition();
    inline void AddCameraLookAtPosition(float time);
    void AdjustLookatToAvoidCameraFlip();

    // A fixed direction from the focus actor
    void MaintainVectorRelativeToFocusActor(const vector3& direction, float blend, float turnSpeed, float heightRange);
    void HaltMaintainingRelativeVector();
    void MaintainLookatVectorRelativeToFocusActor(const vector3& direction);
    void HaltMaintainingLookatRelativeVector();
    vector3 DesiredLookatMaintainingRelativeVector();
    vector3 CalculateDesiredPositionVectorRelativeToFocusActor();
    inline void UpdateDesiredTurnWhileMaintainingRelativeVector();
    inline void UpdateDesiredYOffsetWhileMaintainingRelativeVector();
};

#ifdef TARGET_GC
typedef char CFreeFollowCameraBehavior_has_1824_bytes[sizeof(CFreeFollowCameraBehavior) == 1824 ? 1 : -1];
#endif

// Small functions that are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "free_follow_camera_inlines"
inline CFreeFollowCameraBehavior::CActorsToFollowList::Allocator::Allocator() {}
inline CFreeFollowCameraBehavior::CActorsToFollowList::iterator& CFreeFollowCameraBehavior::CActorsToFollowList::iterator::operator++() {
    m_position = m_position->m_next;
    return *this;
}
inline bool CFreeFollowCameraBehavior::CActorsToFollowList::iterator::operator!=(const iterator& other) const { return m_position != other.m_position; }
inline CFreeFollowCameraBehavior::CActorsToFollow::~CActorsToFollow() {}
#pragma interface

#endif
