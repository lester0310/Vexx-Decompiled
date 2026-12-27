// Vexx (GJXP51) - CFreeFollowCameraBehavior: keeps the camera behind the focus actor
// Range: 0x8020F0EC - 0x80215604 (25880 bytes, 60 functions). INFERRED: the file name, from the class.
// Owns .rodata 0x8028A638-0x8028AA08, so the constants must stay literals, and .data 0x802A80F0-0x802A8100.
#pragma implementation "free_follow_camera.hpp"
#include "game/camera_math.hpp"
#include "game/free_follow_camera.hpp"
#include "game/collision_subspace.hpp"
#include "game/follow_camera_parameters.hpp"
#include "game/x_vector.hpp"
// Inline functions of this file are only used in place: the name keeps the compiler from writing separate copies.
#pragma interface "free_follow_camera_inlines"

typedef x_std::vector<vector3> PointList;
// A list whose constructor and destructor are calls
struct LocalPointList : PointList {
    LocalPointList(const x_std::allocator& allocator = x_std::allocator());
    ~LocalPointList();
};

// Memory for a few objects of one size
struct BlockPool {
    int words[5];
};
// The initializer below fills the two global lists. Their types have no constructor, so that the compiler does not write a second one.
struct PointListMemory {
    int allocator;
    vector3* first;
    vector3* last;
    vector3* capacity;
};
struct DistanceList {  // x_std::vector<float>
    int allocator;
    float* first;
    float* last;
    float* capacity;
    float& operator[](unsigned int index) { return first[index]; }
};
struct xcolor {
    unsigned char r, g, b, a;
    xcolor(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha = 255) {
        a = alpha;
        r = red;
        g = green;
        b = blue;
    }
};
struct CGameSettings {
    int unknown0[5];
    int m_avoidedKinds;  // 20: the actors that the camera avoids
};
struct CGame {
    char unknown0[156];
    const CGameSettings* m_settings;  // 156
};
class CDebugI;

extern "C" {
extern CGame* _g_Game;
extern float fCAMERA_VIRTUAL_COLL_RADIUS;          // radius of the camera in tests
extern float fCAMERA_INPUT_DRIVEN_SPIN_YAW_DELTA_PER_SECOND;          // degrees that the user can turn in a second
extern const float lbl_8026D6B8;    // time of one frame
extern CDebugI Bruce;

float x_acos__Ff(float);
float x_cos__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float x_ModAngle__Ff(float);
float x_ModAngle2__Ff(float);
int x_sprintf__FPcPCce(char* out, const char* format, ...);
const char* fs__FPCce(const char* format, ...);
void PrintToScreen(CDebugI&, float x, float y, const char* format, ...);
void FloatBlend__FffRffi(float current, float target, float& result, float rate, int ticks);
float FloatCosBlend__Fffff(float a, float b, float x, float end);
float LineValueAtGivenX__Ffffff(float x0, float y0, float x1, float y1, float x);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(const vector3& current, const vector3& target, float rate, int ticks);

void push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(PointList*, const vector3&);
void reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(PointList*, unsigned int);
void clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(PointList*);
void push_back__Q25x_std32vector_f_Q25x_std12allocator_f__FRCf(DistanceList*, const float&);
void reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(DistanceList*, unsigned int);
void clear__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(DistanceList*);
void fn_8022F88C(DistanceList*, int) __asm__("__dt__Q25x_std32vector_f_Q25x_std12allocator_f__Fv");
void __ct__9BlockPoolFii(BlockPool*, int size, int count);
void __dt__9BlockPoolFv(BlockPool*, int);
void* Allocate__9BlockPoolFv(BlockPool*);
void Free__9BlockPoolFPv(BlockPool*, void*);
void GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(const vector3& a, const vector3& b, const vector3& c, PointList& points, int depth);
PointList& GenerateGeodesicDomePoints__Fv();
void __sinit_FreeFollowCameraBehavior_cpp(int initialize, int priority);
void _GLOBAL__I_FreeFollowCameraBehavior_cpp();
void _GLOBAL__D_FreeFollowCameraBehavior_cpp();
}

// Inline functions of the math library. INFERRED: their names
inline float Lesser(float a, float b) { return a <= b ? a : b; }
inline float Greater(float a, float b) { return a >= b ? a : b; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }
inline void Zero(vector3& v) { v.x = v.y = v.z = 0.0f; }
inline vector3 operator/(const vector3& a, float divisor) { return a * (1.0f / divisor); }
inline void TurnAroundY(vector3& v, float angle) {
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    float turned = cosine * v.x + sine * v.z;
    v.z = cosine * v.z - sine * v.x;
    v.x = turned;
}
// A turn around an axis
struct CTurn : quaternion {
    CTurn(const vector3& axis, float angle) {
        float sine, cosine;
        x_sincos__FfRfRf(angle * 0.5f, sine, cosine);
        w = cosine;
        x = axis.x * sine;
        y = axis.y * sine;
        z = axis.z * sine;
    }
};
inline vector3 operator*(const quaternion& q, const vector3& v) {
    vector3 axis(q.x, q.y, q.z);
    vector3 once, twice;
    once = axis.Cross(v);
    twice = axis.Cross(once);
    once *= 2.0f * q.w;
    twice *= 2.0f;
    axis = v + once;
    axis += twice;
    return axis;
}

// Tests of actors and cameras. INFERRED: the names
inline const vector3& Velocity(const CActor& actor) { return actor.m_physics ? actor.m_physics->m_velocity : CActor::m_ZeroVector; }
inline bool HasSetting(const CActor& actor, unsigned int setting) {
    bool set = true;
    if (!(actor.m_settings & setting))
        set = false;
    return set;
}
inline bool HasCollision(const CActor& actor) {
    bool has = true;
    if (!actor.m_collision.Get())
        has = false;
    return has;
}
inline bool IsCollidable(const CActor& actor) {
    bool collidable = false;
    if (HasSetting(actor, CActor::kCollides) && actor.m_isActive && HasCollision(actor))
        collidable = true;
    return collidable;
}
inline bool CanTurn(const CBlendedCamera& camera) {
    bool result = false;
    if (camera.m_controlTime <= 0 || (camera.m_flags & 32))
        result = true;
    return result;
}
inline bool IsBehindPortal(const CThirdPersonCamera& camera) {
    bool result = true;
    if (!camera.m_portal)
        result = false;
    return result;
}
inline void Place(CActor* actor, const vector3& position) { actor->SetPosition(position); }

inline const CActor* CFreeFollowCameraBehavior::CameraFocusActor() const {
    const CActor* focus = 0;
    if (Camera())
        focus = GetThirdPersonCamera()->m_focusActor.Get();
    return focus;
}
inline float CFreeFollowCameraBehavior::Distance() const { return m_lookAtDistance; }
inline float CFreeFollowCameraBehavior::Radius1() const { return m_radius1 + m_additionalRadius + unknown1816; }
inline float CFreeFollowCameraBehavior::Radius4() const { return m_radius4 + m_additionalRadius + unknown1816; }
inline float CFreeFollowCameraBehavior::DesiredDistanceFromFollowPoint(float distance) const {
    if (distance < Radius2())
        return Radius2();
    if (distance < Radius3())
        return distance;
    return Radius3();
}
inline void CFreeFollowCameraBehavior::CalculateCommonDeltas() {
    m_toLookAt = Camera()->LookAtPosition();
    m_toLookAt -= m_position;
    m_forward = m_toLookAt;
    m_forward.y = 0.0f;
    m_lookAtDistance = m_forward.Length();
}
inline void CFreeFollowCameraBehavior::UpdatePositionVerticalBlendSpeed() {
    const vector3& place = m_position;
    vector3 follow = PointToFollow();
    m_desiredVerticalBlend = DesiredPositionVerticalBlendSpeed(place.y - follow.y);
    FloatBlend__FffRffi(m_verticalBlend, m_desiredVerticalBlend, m_verticalBlend, 0.1f, 1);
}
inline void CFreeFollowCameraBehavior::MarkActorsToBeEnded() {
    if (m_followed.size()) {
        for (CActorsToFollow::iterator it = m_followed.begin(); it != m_followed.end(); ++it) {
            ActorToFollowInfo* info = CActorsToFollow::Info(it);
            if (!CActorsToFollow::Actor(it))
                info->m_isEnding = 1;
        }
    }
}
inline void CFreeFollowCameraBehavior::RemoveEndedActorsToKeepInView() {
    if (m_followed.size()) {
        for (CActorsToFollow::iterator it = m_followed.begin(); it != m_followed.end();) {
            ActorToFollowInfo* info = CActorsToFollow::Info(it);
            bool ended = info->m_isEnding && info->m_weight == 0.0f;
            if (ended)
                it = m_followed.erase(it);
            else
                ++it;
        }
    }
}
inline void CFreeFollowCameraBehavior::UpdateActorsToKeepInViewPositions() {
    for (CActorsToFollow::iterator it = m_followed.begin(); it != m_followed.end(); ++it) {
        ActorToFollowInfo* info = CActorsToFollow::Info(it);
        if (!info->m_isEnding) {
            CActor* actor = CActorsToFollow::Actor(it);
            if (actor)
                info->m_position = actor->CameraTrackingPosition();
        }
    }
}
inline void CFreeFollowCameraBehavior::BlendActorPullWeightTowardDesired() { FloatBlend__FffRffi(m_pullWeight, m_desiredPullWeight, m_pullWeight, 0.1f, 1); }
inline void CFreeFollowCameraBehavior::BlendAdditionalRadiusTowardsDesired() {
    FloatBlend__FffRffi(m_additionalRadius, m_desiredAdditionalRadius, m_additionalRadius, 0.1f, 1);
}
inline void CFreeFollowCameraBehavior::CalculateDesiredAdditionalRadius() {
    if (m_followed.size()) {
        vector3 offset = m_finalLookAt;
        offset -= m_defaultLookAt;
        m_desiredAdditionalRadius = offset.Length();
        m_desiredAdditionalRadius += 2.0f * Absolute(offset.y);
    } else {
        m_desiredAdditionalRadius = 0.0f;
    }
}
inline void CFreeFollowCameraBehavior::CalculateCurrentFinalLookatPosition() {
    if (m_keepsLookAtVector) {
        m_finalLookAt = DesiredLookatMaintainingRelativeVector();
    } else {
        m_finalLookAt = m_defaultLookAt;
        m_finalLookAt += m_pull;
    }
}
inline void CFreeFollowCameraBehavior::AdvanceRadii() {
    FloatBlend__FffRffi(m_radius1, m_desiredRadius1, m_radius1, 0.1f, 1);
    FloatBlend__FffRffi(m_radius2, m_desiredRadius2, m_radius2, 0.1f, 1);
    FloatBlend__FffRffi(m_radius3, m_desiredRadius3, m_radius3, 0.1f, 1);
    FloatBlend__FffRffi(m_radius4, m_desiredRadius4, m_radius4, 0.1f, 1);
}
inline void CFreeFollowCameraBehavior::AdvanceVerticalDifferenceRangeExtents() {
    float below = m_desiredBelow;
    if (m_overrideBelow != -1.0f)
        below = m_overrideBelow;
    float above = m_desiredAbove;
    if (m_overrideAbove != -1.0f)
        above = m_overrideAbove;
    FloatBlend__FffRffi(m_distanceBelow, below, m_distanceBelow, 0.1f, 1);
    FloatBlend__FffRffi(m_distanceAbove, above, m_distanceAbove, 0.1f, 1);
}
inline void CFreeFollowCameraBehavior::UpdateDesiredTurnWhileMaintainingRelativeVector() {
    float target = 0.0f;
    float rate = 0.02f;
    if (m_userTurn != 0.0f && m_relativeTurnSpeed != 0.0f) {
        target = m_userTurn * (m_relativeTurnSpeed * 0.0174532924f);
        rate = 0.2f;
    }
    FloatBlend__FffRffi(m_relativeTurn, target, m_relativeTurn, rate, 1);
}
inline void CFreeFollowCameraBehavior::UpdateDesiredYOffsetWhileMaintainingRelativeVector() {
    float target = 0.0f;
    if (m_userHeight != 0.0f && m_relativeHeightRange != 0.0f)
        target = -m_userHeight * m_relativeHeightRange;
    FloatBlend__FffRffi(m_relativeHeight, target, m_relativeHeight, 0.1f, 1);
}

inline void DestroyPoints(PointList& points) {
    clear__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__Fv(&points);
    x_std::deallocate(points.first);
}

// The variables of the file: .data 0x802A80F0-0x802A8100, .bss 0x8031F4A4-0x8031F4D8
CActor::dynamic_cast_info_type CFreeFollowCameraBehavior::m_dynamic_cast_info __attribute__((aligned(8))) = {&CCameraBehavior::m_dynamic_cast_info};
extern "C" {
float fMAX_OCCLUSION_TIME_ALLOWED = 0.05f;  // time that the view may stay blocked
int kCollisionAvoidanceTypes = 0;           // the kinds of actors that block the view
int hasGeneratedPoints_3400 = 0;                       // the dome is made
PointListMemory points_3396;
DistanceList distanceToCamera_3559;                  // distances of the dome points
BlockPool s_FreeFollowCameraPool;                     // memory of the behaviors
}
inline PointList& DomePoints() { return reinterpret_cast<PointList&>(points_3396); }  // directions of the dome

// 0x8020F0EC
CFreeFollowCameraBehavior::CFreeFollowCameraBehavior(const char* name, const char* className, const char* geometryFileName)
    : CCameraBehavior(name, className, geometryFileName) {
    Initialize();
}

extern const char lbl_8028A638[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8028A664[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8028A680[] = "Filename not saved in release builds.";

// 0x8020F154: Initialize
void CFreeFollowCameraBehavior::Initialize() {
    m_testsFromFocus = 0;
    m_userHeightOffset = 0.0f;
    m_heightOffset = 0.0f;
    m_yawFlags = 0;
    m_lookAtBlendOverride = 0.0f;
    unknown1812 = 0.0f;
    unknown1816 = 0.0f;
    m_additionalRadius = 0.0f;
    m_desiredAdditionalRadius = 0.0f;
    m_lookAtBlendTime = 0.0f;
    m_collisionCount = 0;
    m_keepsRelativeVector = 0;
    Zero(m_relativeVector);
    m_keepsLookAtVector = 0;
    Zero(m_lookAtVector);
    m_relativeBlend = 0.1f;
    if (Camera()) {
        m_defaultLookAt = Camera()->LookAtPosition();
        m_finalLookAt = Camera()->LookAtPosition();
    } else {
        Zero(m_defaultLookAt);
        Zero(m_finalLookAt);
    }
    Zero(m_pull);
    unknown1768 = 0;
    m_hasFixedHeight = 0;
    m_pullWeight = 0.0f;
    m_desiredPullWeight = 0.0f;
    m_lastTime = 0.0f;
    m_userTurn = 0.0f;
    m_userHeight = 0.0f;
    m_yawSpeed = 0.0f;
    m_lastYawSpeed = 0.0f;
    Zero(unknown1780);
    Zero(m_additionalMovement);
    m_hasDesiredYaw = 0;
    m_desiredYaw = 0.0f;
    m_rampBelow = FreeFollowCamBehParameters.m_value44;
    m_rampAbove = FreeFollowCamBehParameters.m_value32;
    m_radius1 = FreeFollowCamBehParameters.m_radius1;
    m_radius2 = FreeFollowCamBehParameters.m_radius2;
    m_radius3 = FreeFollowCamBehParameters.m_radius3;
    m_radius4 = FreeFollowCamBehParameters.m_radius4;
    m_desiredRadius1 = FreeFollowCamBehParameters.m_radius1;
    m_desiredRadius2 = FreeFollowCamBehParameters.m_radius2;
    m_desiredRadius3 = FreeFollowCamBehParameters.m_radius3;
    m_desiredRadius4 = FreeFollowCamBehParameters.m_radius4;
    m_distanceBelow = FreeFollowCamBehParameters.m_distanceBelow;
    m_distanceAbove = FreeFollowCamBehParameters.m_distanceAbove;
    m_overrideAbove = m_overrideBelow = -1.0f;
    m_desiredBelow = m_distanceBelow;
    m_desiredAbove = m_distanceAbove;
    m_occludedTime = 0.0f;
    m_escapeTime = 0.0f;
    Zero(m_escapeTo);
    m_desiredLookAtBlend = m_lookAtBlend = 0.05f;
    m_verticalBlend = FreeFollowCamBehParameters.m_value28;
    m_desiredVerticalBlend = FreeFollowCamBehParameters.m_value28;
    m_followDistance = 10.0f;
    m_timeToReachMaxStrength = 0.0f;
    m_timeToTurnOff = 0.0f;
    SetCollision(fCAMERA_VIRTUAL_COLL_RADIUS, 0);
    m_collision->AddSphereParts(1, 0.0f);
    CCollisionPart* part = m_collision->m_parts[0];
    part->SetRadius(fCAMERA_VIRTUAL_COLL_RADIUS);
    part->m_info.m_position = vector3(0.0f, 0.0f, 0.0f);
    part->m_isSolid = 1;
    part->m_isActive = 1;
    AddPhysics();
    m_physics->SetMass(10.0f);
    m_physics->m_gravity = 0.0f;
    m_physics->m_friction = 0.0f;
    m_physics->m_elasticity = 0.01f;
    kCollisionAvoidanceTypes = _g_Game->m_settings->m_avoidedKinds | 0x102;
    SetCollides(1);
    m_settings &= ~0x10;
    m_collidesWith = kCollisionAvoidanceTypes;
    unknown115 = 1;
    reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(&DomePoints(), 1000);
    reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(&distanceToCamera_3559, 1000);
}

extern const float lbl_8028A6C0 = 0.0f;

// 0x8020F4F4: removes the actors that are followed for a time
void CFreeFollowCameraBehavior::RemoveAllActorsToKeepInView() {
    for (CActorsToFollow::iterator it = m_followed.begin(); it != m_followed.end();) {
        int remove = 0;
        if (CActorsToFollow::Actor(it)) {
            ActorToFollowInfo info = *CActorsToFollow::Info(it);
            if (!info.m_isKept)
                remove = 1;
        }
        if (remove)
            it = m_followed.erase(it);
        else
            ++it;
    }
}

// 0x8020F628: ActorWeight
float CFreeFollowCameraBehavior::ActorWeight(const CActor* actor) {
    float weight = 0.0f;
    if (GetThirdPersonCamera()->m_focusActor.Get()) {
        vector3 offset = actor->m_position;
        offset -= GetThirdPersonCamera()->FocusActorPosition();
        float full = m_followDistance * 0.4f;
        float distance = offset.Length();
        if (distance < m_followDistance) {
            if (distance < full) {
                weight = 1.0f;
            } else {
                float range = m_followDistance - full;
                float over = distance - full;
                weight = 1.0f - over / range;
            }
        }
    }
    return weight;
}

// 0x8020F748: UpdateActorsToKeepInViewWeights
void CFreeFollowCameraBehavior::UpdateActorsToKeepInViewWeights() {
    for (CActorsToFollow::iterator it = m_followed.begin(); it != m_followed.end(); ++it) {
        ActorToFollowInfo* info = CActorsToFollow::Info(it);
        float weight = 0.0f;
        float rate = 0.03f;
        if (!info->m_isEnding) {
            const CActor* actor = CActorsToFollow::Actor(it);
            if (!info->m_isAttenuated)
                weight = 1.0f;
            else if (actor)
                weight = ActorWeight(actor);
        } else {
            rate = 0.1f;
        }
        FloatBlend__FffRffi(info->m_weight, weight, info->m_weight, rate, 1);
    }
}

// 0x8020F860: CalculateActorsToKeepInViewPull
void CFreeFollowCameraBehavior::CalculateActorsToKeepInViewPull() {
    vector3 total(0.0f, 0.0f, 0.0f);
    vector3 pull(0.0f, 0.0f, 0.0f);
    int count = 0;
    if (GetThirdPersonCamera()->m_focusActor.Get()) {
        CActorsToFollow::iterator it;
        for (it = m_followed.begin(); it != m_followed.end(); ++it) {
            ActorToFollowInfo* info = CActorsToFollow::Info(it);
            if (info->m_isAttenuated) {
                count++;
                vector3 offset = info->m_position;
                offset -= GetThirdPersonCamera()->FocusActorPosition();
                offset *= info->m_weight;
                offset *= 0.5f;
                total += offset;
            }
        }
        if (count) {
            if (count > 1)
                total *= 2.0f / count;
            pull = total;
            pull.y *= 0.25f;
        }
    }
    m_pull = LinearVector3Blend__FRC7vector3RC7vector3fi(m_pull, pull, 0.2f, 1);
    m_pull *= m_pullWeight;
}

// 0x8020FB00: ActorsToKeepInViewDebugInfo
void CFreeFollowCameraBehavior::ActorsToKeepInViewDebugInfo() {
    char text[56];
    CActorsToFollow::iterator it;
    for (it = m_followed.begin(); it != m_followed.end(); ++it) {
        ActorToFollowInfo* info = CActorsToFollow::Info(it);
        const CActor* actor = CActorsToFollow::Actor(it);
        if (actor)
            x_sprintf__FPcPCce(text, "%s wt:%6.3f %s", actor->m_name.c_str(), info->m_weight, info->m_isAttenuated ? "" : "NA");
        else
            x_sprintf__FPcPCce(text, "NULL wt:%6.3f %s", info->m_weight, info->m_isAttenuated ? "" : "NA");
    }
}

// 0x8020FC24: Radius2
float CFreeFollowCameraBehavior::Radius2() const {
    float radius = m_radius2;
    const CActor* focus = CameraFocusActor();
    if (focus && !m_followed.size()) {
        vector3 movement = GetThirdPersonCamera()->FocusActorPosition();
        movement -= focus->m_lastPosition;
        movement.y = 0.0f;
        if (movement.LengthSquared() <= 0.0f)
            radius = (m_radius3 - m_radius2) * 0.5f + m_radius2;
    }
    return radius + m_additionalRadius + unknown1816;
}

// 0x8020FD30: Radius3
float CFreeFollowCameraBehavior::Radius3() const {
    float radius = m_radius3;
    const CActor* focus = CameraFocusActor();
    if (focus && !m_followed.size()) {
        vector3 movement = GetThirdPersonCamera()->FocusActorPosition();
        movement -= focus->m_lastPosition;
        movement.y = 0.0f;
        if (movement.LengthSquared() <= 0.0f)
            radius = (m_radius3 - m_radius2) * 0.5f + m_radius2;
    }
    return radius + m_additionalRadius + unknown1816;
}


// 0x8020FE3C: GetTAConeApex
vector3 CFreeFollowCameraBehavior::GetTAConeApex() {
    vector3 apex = m_defaultLookAt;
    if (Camera()) {
        apex = Camera()->LookAtPosition();
        if (GetThirdPersonCamera()->m_focusActor.Get()) {
            vector3 from = GetThirdPersonCamera()->m_focusActor.Get()->m_position;
            CCollision collision;
            const CActor* focus;
            vector3 move = GetThirdPersonCamera()->m_focusActor.Get()->ForwardInWorld() *
                -(focus = GetThirdPersonCamera()->m_focusActor.Get(), focus->CurrentVelocity()->Dot(focus->ZAxisInWorld()));
            if (move.LengthSquared() > 0.001f &&
                m_level->FindClosestBlockingCollisionFromSphere(collision, 0, kCollisionAvoidanceTypes, from, move, 0.0f))
                apex = collision.SourcePosition();
            else
                apex = from + move;
        }
    }
    return apex;
}

// 0x80210090: TAConeBaseRadius
float CFreeFollowCameraBehavior::TAConeBaseRadius() const {
    float radius = 0.85f;
    if (CameraFocusActor()) {
        float speed = Lesser(1.0f, Velocity(*CameraFocusActor()).Length() / 6.0f);
        radius = 0.85f + speed * 0.65f;
    }
    return radius;
}

// 0x80210194: CalculateTerrainAvoidanceHintVector
int CFreeFollowCameraBehavior::CalculateTerrainAvoidanceHintVector(vector3& hint, const vector3& position, float) {
    const float scale = 0.25f;
    int found = 0;
    Zero(hint);
    m_cone.level = m_level;
    m_cone.SetDebug(m_isShown);
    m_cone.SetParameters(0.75f, 1, 5, 0);
    vector3 apex = GetTAConeApex();
    m_cone.SetAxis(apex, position);
    float radius = TAConeBaseRadius();
    m_cone.SetBaseRadius(radius);
    m_cone.SetApexRadius(radius * 0.35f);
    vector3 point;
    switch (m_cone.GetAverageBasePoint(point)) {
    case 1:
        found = 1;
        hint = point;
        hint -= position;
        break;
    case 0: {
        found = 1;
        vector3 offset = point;
        offset -= position;
        hint = offset;
        break;
    }
    case 2:
        break;
    default:
        found = 0;
        break;
    }
    hint *= scale;
    return found;
}

extern const float lbl_8028A760 = 0.0f;

// 0x802103DC: TestForOcclusion
int CFreeFollowCameraBehavior::TestForOcclusion() const {
    if (CameraFocusActor() && !IsBehindPortal(*GetThirdPersonCamera()) && IsCollidable(*CameraFocusActor()) &&
        IsCollidable(*Camera())) {
        CCollision collision;
        vector3 from = m_position;
        vector3 to = CameraFocusActor()->m_position;
        if (m_testsFromFocus == 1) {
            vector3 swap = from;
            from = to;
            to = swap;
        }
        vector3 move = to;
        move -= from;
        if (m_level->FindClosestBlockingCollisionFromSphere(collision, 0, kCollisionAvoidanceTypes, from, move, 0.0f))
            return 1;
    }
    return 0;
}

// 0x80210670: PointToFollow
vector3 CFreeFollowCameraBehavior::PointToFollow() {
    const CActor* focus = CameraFocusActor();
    vector3 point = Camera()->LookAtPosition();
    if (m_followed.size())
        point = m_finalLookAt;
    else if (focus)
        point = GetThirdPersonCamera()->FocusActorPosition();
    return point;
}


// 0x80210778: CalculateDesiredPosition
vector3 CFreeFollowCameraBehavior::CalculateDesiredPosition(float time) {
    vector3 desired;
    vector3 offset;
    vector3 position;
    vector3 follow = PointToFollow();
    position = m_position;
    offset = m_position;
    offset.x -= follow.x;
    offset.y = 0.0f;
    offset.z -= follow.z;
    desired = m_position;
    float distance = offset.Length();
    if (distance == 0.0f) {
        vector3 away(0.0f, 0.0f, 1.0f);
        away += follow;
        return away;
    }
    SetLength(offset, DesiredDistanceFromFollowPoint(distance));
    desired = follow;
    desired += offset;
    desired.y = DesiredYCoordinate(follow.y, distance);
    float blend;
    if (m_followed.size())
        blend = 0.1f;
    else
        blend = CalculatePosBlendFromActorCameraDistance(distance);
    int ticks = static_cast<int>(time / lbl_8026D6B8);
    const vector3& start = m_position;
    float y = desired.y;
    desired.y = 0.0f;
    vector3 from = start;
    from.y = 0.0f;
    vector3 next = LinearVector3Blend__FRC7vector3RC7vector3fi(from, desired, blend, ticks);
    FloatBlend__FffRffi(start.y, y, next.y, m_verticalBlend, ticks);
    return next;
}

// 0x80210A90: DesiredPositionVerticalBlendSpeed
float CFreeFollowCameraBehavior::DesiredPositionVerticalBlendSpeed(float difference) const {
    float speed = FreeFollowCamBehParameters.m_value28;
    if (m_userHeight != 0.0f) {
        speed = 0.1f;
    } else if (Distance() < Radius2()) {
        speed = 0.1f;
    } else if (GetThirdPersonCamera()->m_focusActor.Get()) {
        if (Velocity(*GetThirdPersonCamera()->m_focusActor.Get()).LengthSquared() > 0.01f) {
            if (difference > m_rampAbove) {
                if (difference < FreeFollowCamBehParameters.m_value36)
                    speed = LineValueAtGivenX__Ffffff(m_rampAbove, FreeFollowCamBehParameters.m_value28, FreeFollowCamBehParameters.m_value36, FreeFollowCamBehParameters.m_value40, difference);
                else
                    speed = FreeFollowCamBehParameters.m_value40;
            } else if (difference < m_rampBelow) {
                if (difference > FreeFollowCamBehParameters.m_value48)
                    speed = LineValueAtGivenX__Ffffff(m_rampBelow, FreeFollowCamBehParameters.m_value28, FreeFollowCamBehParameters.m_value48, FreeFollowCamBehParameters.m_value52, difference);
                else
                    speed = FreeFollowCamBehParameters.m_value52;
            }
        }
    }
    return speed;
}

// 0x80210BEC: CalculatePosBlendFromActorCameraDistance
float CFreeFollowCameraBehavior::CalculatePosBlendFromActorCameraDistance(float distance) const {
    if (distance < Radius1())
        return 1.0f;
    if (distance < Radius2()) {
        float blend = FreeFollowCamBehParameters.m_value16;
        float slope = blend / (Radius1() - Radius2());
        return (distance - Radius1()) * slope + FreeFollowCamBehParameters.m_value16;
    }
    if (distance < Radius3())
        return 0.0f;
    if (distance < Radius4()) {
        float blend = FreeFollowCamBehParameters.m_value16;
        float slope = blend / (Radius4() - Radius3());
        return (distance - Radius3()) * slope;
    }
    return FreeFollowCamBehParameters.m_value16;
}

// 0x80210D28: PivotPointForSpin
vector3 CFreeFollowCameraBehavior::PivotPointForSpin() const {
    vector3 pivot;
    const CThirdPersonCamera* camera = GetThirdPersonCamera();
    if (camera) {
        if (camera->m_focusActor.Get()) {
            pivot = camera->FocusActorPosition();
            pivot.y += 0.5f;
        } else {
            pivot = camera->LookAtPosition();
        }
    } else {
        pivot = Camera()->LookAtPosition();
    }
    return pivot;
}

// 0x80210E54: TestForSpinBlocked
int CFreeFollowCameraBehavior::TestForSpinBlocked(float angle) const {
    int blocked = 0;
    vector3 pivot = CameraFocusActor()->m_position;
    vector3 target = RotateAboutPosition(m_position, pivot, angle);
    CCollision collision;
    vector3 from = pivot;
    vector3 move = target;
    move -= from;
    if (m_level->FindClosestBlockingCollisionFromSphere(collision, CameraFocusActor(), kCollisionAvoidanceTypes, from, move, 0.15f)) {
        float twice = angle * 2.0f;
        target = RotateAboutPosition(m_position, pivot, twice);
        from = pivot;
        move = target;
        move -= from;
        if (m_level->FindClosestBlockingCollisionFromSphere(collision, CameraFocusActor(), kCollisionAvoidanceTypes, from, move, 0.15f))
            blocked = 1;
    }
    return blocked;
}

// 0x802110AC: MovementDueToYawChange
vector3 CFreeFollowCameraBehavior::MovementDueToYawChange(float speed, float time) {
    vector3 movement(0.0f, 0.0f, 0.0f);
    if (time != 0.0f) {
        vector3 pivot = PivotPointForSpin();
        vector3 offset = m_position;
        offset -= pivot;
        movement = RotateAboutPosition(m_position, pivot, time * speed);
        movement -= m_position;
    }
    return movement;
}

// 0x802111F4: DoNextPosition
void CFreeFollowCameraBehavior::DoNextPosition(float time) {
    vector3 hint(0.0f, 0.0f, 0.0f);
    vector3 turned(0.0f, 0.0f, 0.0f);
    vector3 wanted = m_position;
    if (m_occludedTime > fMAX_OCCLUSION_TIME_ALLOWED) {
        m_escapeTo = NewBruteForceOcclusionResolution();
        if (m_escapeTo == vector3(0.0f, 0.0f, 0.0f))
            return;
        const vector3& place = m_position;
        m_escapeTime = m_escapeDuration = (m_escapeTo - place).Length() / 5.0f;
        m_occludedTime = 0.0f;
    }
    if (m_escapeTime > 0.0f) {
        m_escapeTime -= time;
        const vector3& place = m_position;
        vector3 move = m_escapeTo - place;
        float amount = 1.0f - m_escapeTime / m_escapeDuration;
        wanted += move * amount;
        if (move.Length() < 0.005)
            m_escapeTime = 0.0f;
    } else {
        if (m_keepsRelativeVector)
            wanted = CalculateDesiredPositionVectorRelativeToFocusActor();
        else
            wanted = CalculateDesiredPosition(time);
    }
    wanted += unknown1780;
    turned = MovementDueToYawChange(time, m_yawSpeed);
    if (IsCollidable(*Camera()) && CameraFocusActor()) {
        if (!CalculateTerrainAvoidanceHintVector(hint, wanted, time))
            Zero(hint);
    }
    wanted += hint;
    if (GetThirdPersonCamera()->m_focusActor.Get()) {
        const float push = 0.1f;
        const CActor* leader = GetThirdPersonCamera()->m_focusActor.Get();
        vector3 heading = Velocity(*leader);
        heading.y = 0.0f;
        float speed = heading.Length();
        if (speed > 0.001f) {
            Divide(heading, speed);
            vector3 direction = wanted - GetThirdPersonCamera()->FocusActorPosition();
            Normalize(direction);
            float amount = Greater(0.0f, direction.Dot(heading));
            const CActor* focus = GetThirdPersonCamera()->m_focusActor.Get();
            float side = focus->YawTo(GetThirdPersonCamera()->FocusActorPosition() + direction) > 0.0f ? -1.0f : 1.0f;
            vector3 across = direction.Cross(vector3(0.0f, 1.0f, 0.0f));
            wanted += across * push * amount * side;
        }
    }
    vector3 movement = wanted;
    movement -= m_position;
    movement += turned;
    unknown1808 = 0;
    if ((m_userTurn != 0.0f || m_userHeight != 0.0f) && (m_yawFlags & 2))
        movement = AdjustMovementForOccludingGeometry(movement);
    if (IsCollidable(*this) && m_escapeTime <= 0.0f) {
        CCollision collision;
        if (m_level->FindClosestBlockingCollisionFromSphere(collision, 0, kCollisionAvoidanceTypes, GetThirdPersonCamera()->FocusActorPosition(),
                movement + m_position - GetThirdPersonCamera()->FocusActorPosition(), 0.1f))
            return;
    }
    m_collisionCount = 0;
    vector3& total = m_movement;
    total += movement;
    vector3 before = m_position;                    // the original keeps this copy, nothing reads it
    m_lastMovement = movement;
    CCollisionSubspace subspace;
    Move(subspace);
    if (m_isShown) {
        char text[64];
        x_sprintf__FPcPCce(text, "FF Collisions : %d", m_collisionCount);
    }
}


// 0x80211BE8: AdjustMovementForOccludingGeometry
vector3 CFreeFollowCameraBehavior::AdjustMovementForOccludingGeometry(const vector3 movement) {
    const CBlendedCamera* camera = Camera();
    vector3 adjusted = movement;
    vector3 from = camera->LookAtPosition();
    vector3 move = m_position;
    move += adjusted;
    move -= from;
    CCollision collision;
    if (m_level->FindClosestBlockingCollisionFromSphere(collision, 0, kCollisionAvoidanceTypes, from, move, fCAMERA_VIRTUAL_COLL_RADIUS)) {
        adjusted = collision.SourcePosition();
        if ((adjusted - camera->LookAtPosition()).Length() < Radius1())
            return movement;
        adjusted -= m_position;
    }
    return adjusted;
}

// 0x80211E08: UpdateLookatYBlend
void CFreeFollowCameraBehavior::UpdateLookatYBlend(float time) {
    const CActor* focus = GetThirdPersonCamera()->m_focusActor.Get();
    if (focus) {
        float y = 0.0f;
        Camera()->NormalizedScreenCoordinates(GetThirdPersonCamera()->FocusActorPosition(), 0, &y, 1.0f, 1.0f);
        int outside = 1;
        if (y < 1.0f && y > -0.9f)
            outside = 0;
        float weight = y;
        weight *= weight;
        weight *= weight;
        if (outside) {
            m_desiredLookAtBlend = Greater(weight * 0.5f, m_desiredLookAtBlend);
            m_lookAtBlendTime = 1.0f;
        } else if (m_lookAtBlendTime <= 0.0f) {
            m_desiredLookAtBlend = 0.01f;
        } else if (Absolute(Velocity(*focus).y) < 0.001f) {
            m_lookAtBlendTime -= time;
        }
    } else {
        m_desiredLookAtBlend = 0.5f;
    }
    if (m_lookAtBlendOverride > 0.0f)
        m_desiredLookAtBlend = m_lookAtBlendOverride;
    FloatBlend__FffRffi(m_lookAtBlend, m_desiredLookAtBlend, m_lookAtBlend, 0.03f, 1);
    m_lookAtBlend = Greater(0.0f, Lesser(1.0f, m_lookAtBlend));
}

// 0x80212000: AverageNonAttenuatedActorsToFollow
vector3 CFreeFollowCameraBehavior::AverageNonAttenuatedActorsToFollow() {
    vector3 center(0.0f, 0.0f, 0.0f);
    int count = 0;
    CActorsToFollow::iterator it = m_followed.begin();
    for (; it != m_followed.end(); ++it) {
        ActorToFollowInfo* info = CActorsToFollow::Info(it);
        if (!info->m_isAttenuated) {
            count++;
            center += info->m_position;
        }
    }
    if (count)
        Divide(center, count);
    vector3 average = center;
    for (it = m_followed.begin(); it != m_followed.end(); ++it) {
        ActorToFollowInfo* info = CActorsToFollow::Info(it);
        if (!info->m_isAttenuated) {
            vector3 offset = info->m_position;
            offset -= average;
            offset *= info->m_weight;
            average += offset;
        }
    }
    return average;
}

// 0x8021227C: CalculateCurrentDefaultLookatPosition
void CFreeFollowCameraBehavior::CalculateCurrentDefaultLookatPosition() {
    vector3 point = Camera()->LookAtPosition();
    if (m_followed.size()) {
        if (CameraFocusActor()) {
            vector3 center = const_cast<CActor*>(CameraFocusActor())->CameraTrackingPosition();
            point = center;
            for (CActorsToFollow::iterator it = m_followed.begin(); it != m_followed.end(); ++it) {
                ActorToFollowInfo* info = CActorsToFollow::Info(it);
                if (!info->m_isAttenuated) {
                    vector3 offset = info->m_position;
                    offset -= center;
                    offset *= info->m_weight * 0.5f;
                    point += offset;
                }
            }
        } else {
            point = AverageNonAttenuatedActorsToFollow();
        }
    } else if (CameraFocusActor()) {
        point = GetThirdPersonCamera()->FocusActorTrackingPosition();
    }
    if (!(Camera()->m_flags & 16))
        FloatBlend__FffRffi(m_defaultLookAt.y, point.y, point.y, m_lookAtBlend, 1);
    m_defaultLookAt = point;
}

inline void CFreeFollowCameraBehavior::AddCameraLookAtPosition(float) {
    Camera()->AddLookAtPosition(m_finalLookAt, 1.0f, Priority(1), 0, "FFollow(Ave)");
}


// 0x8021256C: HandleCollisionToActor
void CFreeFollowCameraBehavior::HandleCollisionToActor(CActor& other, CCollision& collision, CCollisionResponse& response) {
    CActor::HandleCollisionToActor(other, collision, response);
    vector3 movement;
    collision.GetBouncedMovement(movement);
    const vector3& normal = collision.m_contact.m_normal;
    float along = movement.Dot(normal);
    movement += normal * (along * 0.0f - along);
    if (movement.Dot(m_lastMovement) >= 0.0f) {
        response.m_hasVelocity = 1;
        response.m_velocity = movement;
    } else {
        response.m_hasVelocity = 1;
        Zero(response.m_velocity);
        response.m_isBlocked = 0;
    }
    m_collisionCount++;
    m_lastCollision = collision;
}

// 0x802126EC: UpdateYawSpeed
void CFreeFollowCameraBehavior::UpdateYawSpeed(float time, float input) {
    float speed = 0.0f;
    if (m_hasDesiredYaw) {
        int turning = 1;
        vector3 offset = m_position;
        offset -= Camera()->LookAtPosition();
        float yaw = x_ModAngle2__Ff(Heading(offset));
        float difference = x_ModAngle2__Ff(x_ModAngle2__Ff(m_desiredYaw) - yaw);
        speed = 8.72664642f;
        if (Absolute(difference) < 0.05f) {
            m_hasDesiredYaw = 0;
            speed = 0.0f;
            turning = 0;
        } else if (Absolute(difference) < 1.57079637f) {
            speed *= FloatCosBlend__Fffff(0.0f, 1.0f, Absolute(difference), 1.57079637f);
            turning = 0;
        }
        if (difference < 0.0f)
            speed = -speed;
        FloatBlend__FffRffi(m_yawSpeed, speed, m_yawSpeed, turning ? 0.15f : 1.0f, static_cast<int>(time / lbl_8026D6B8));
        if ((m_yawFlags & 1) && TestForSpinBlocked(speed * 0.25f))
            m_hasDesiredYaw = 0;
    } else {
        if (CanTurn(*Camera()) && CameraFocusActor() && !m_keepsRelativeVector)
            speed = m_userTurn * input;
        else
            speed = 0.0f;
        if (speed != 0.0f && TestForSpinBlocked(speed * 0.15f))
            speed = 0.0f;
        if (speed != 0.0f && m_yawSpeed == 0.0f)
            Camera()->UserTakingControlOfCamera();
        FloatBlend__FffRffi(m_yawSpeed, speed, m_yawSpeed, 0.75f, static_cast<int>(time / lbl_8026D6B8));
    }
    if (m_isShown)
        PrintToScreen(Bruce, 10.0f, 360.0f, "Des. Yaw Spd : %6.3f", m_yawSpeed);
}

extern const float lbl_8028A85C = 0.1f;


// 0x80212A38: Update
void CFreeFollowCameraBehavior::Update(float time) {
    float extra = m_lastTime != 0.0f ? time - m_lastTime : 0.0f;
    if (extra > 0.005f)
        time = m_lastTime + extra * 0.05f;
    CalculateCommonDeltas();
    SetCollides(IsCollidable(*Camera()));
    EnableNoCameraCollisionFaceFlags();
    CCameraBehavior::Update(time);
    UpdatePositionVerticalBlendSpeed();
    MarkActorsToBeEnded();
    RemoveEndedActorsToKeepInView();
    UpdateActorsToKeepInViewWeights();
    UpdateActorsToKeepInViewPositions();
    if (unknown1768)
        ActorsToKeepInViewDebugInfo();
    BlendActorPullWeightTowardDesired();
    BlendAdditionalRadiusTowardsDesired();
    UpdateUserRadius();
    if (m_isShown)
        fs__FPCce("User Add. Rad. : %6.3f", unknown1816);
    UpdateLookatYBlend(time);
    CalculateCurrentDefaultLookatPosition();
    CalculateActorsToKeepInViewPull();
    CalculateDesiredAdditionalRadius();
    CalculateCurrentFinalLookatPosition();
    if (GetThirdPersonCamera()->m_followFlags & 2) {
        const float near = 4.0f;
        vector3 offset = GetThirdPersonCamera()->FocusActorPosition() - m_position;
        int close = offset.LengthSquared() < near;
        if (time != 0.0f) {
            int occluded = TestForOcclusion();
            if (m_escapeTime <= 0.0f && (occluded || close)) {
                m_occludedTime += time;
                PrintToScreen(Bruce, 10.0f, 320.0f, "Occluded time:%6.3f", m_occludedTime);
            } else {
                m_occludedTime = 0.0f;
            }
            if (!occluded) {
                if (!m_testsFromFocus)
                    m_testsFromFocus = 1;
                else
                    m_testsFromFocus = 0;
            }
            UpdateYawSpeed(time, fCAMERA_INPUT_DRIVEN_SPIN_YAW_DELTA_PER_SECOND * 0.0174532924f);
            CalculateUserDesiredYOffset(time);
        }
        if (Weight() != 0.0f)
            DoNextPosition(time);
        AdvanceRadii();
        AdvanceVerticalDifferenceRangeExtents();
        AddPositionToCamera(m_position, Priority(1), 0, "FFollow");
        if (JustFinishedUserInducedSpin())
            Camera()->HandleUserInducedMovementEnding();
    }
    DisableNoCameraCollisionFaceFlags();
    unknown1780 = LinearVector3Blend__FRC7vector3RC7vector3fi(unknown1780, m_additionalMovement, 0.1f, 1);
    Zero(m_additionalMovement);
    m_lastTime = time;
    m_lastYawSpeed = m_yawSpeed;
    AdjustLookatToAvoidCameraFlip();
    AddCameraLookAtPosition(time);
    m_lookAtBlendOverride = 0.0f;
}

// 0x80213328: AdjustLookatToAvoidCameraFlip
void CFreeFollowCameraBehavior::AdjustLookatToAvoidCameraFlip() {
    if (GetThirdPersonCamera()->m_focusActor.Get()) {
        const vector3& place = m_position;
        const vector3& ahead = m_forward;
        vector3 lookat = m_finalLookAt;
        lookat -= place;
        lookat.y = 0.0f;
        if (ahead.Dot(lookat) < 0.0f) {
            vector3 focus = GetThirdPersonCamera()->m_focusActor.Get()->m_position;
            focus.x -= place.x;
            focus.z -= place.z;
            focus.y = 0.0f;
            if (focus.Dot(ahead) > 0.0f)
                m_finalLookAt = Camera()->LookAtPosition();
        }
    }
}

// 0x802134AC: CalculateUserDesiredYOffset
void CFreeFollowCameraBehavior::CalculateUserDesiredYOffset(float time) {
    const float highest = 5.0f;
    const float lowest = -3.3f;
    const float speed = 10.0f;
    if (m_userHeight != 0.0f && !unknown1808) {
        if (m_userHeight < 0.0f) {
            float step = time * speed;
            m_userHeightOffset = Lesser(highest, m_userHeightOffset + step * Absolute(m_userHeight));
        } else {
            float step = time * speed;
            m_userHeightOffset = Greater(lowest, m_userHeightOffset - step * Absolute(m_userHeight));
        }
        Camera()->m_flags |= 64;
    }
    m_heightOffset = m_userHeightOffset;
}

// 0x80213590: CalculateDesiredPositionVectorRelativeToFocusActor
vector3 CFreeFollowCameraBehavior::CalculateDesiredPositionVectorRelativeToFocusActor() {
    const CActor* focus = GetThirdPersonCamera()->m_focusActor.Get();
    UpdateDesiredTurnWhileMaintainingRelativeVector();
    UpdateDesiredYOffsetWhileMaintainingRelativeVector();
    vector3 offset = m_position;
    offset -= focus->m_position;
    vector3 wanted = focus->WorldDirection(m_relativeVector);
    TurnAroundY(wanted, m_relativeTurn);
    // The game builds the end point and both colours, but the drawing itself is not in this version.
    if (m_isShown) {
        vector3 end = focus->m_position;
        end += wanted;
        xcolor lineColor(255, 0, 0);
        xcolor pointColor(255, 0, 0);
    }
    vector3 current = offset;
    if (!Normalize(current))
        current = wanted;
    float cosine = current.Dot(wanted);
    float angle = x_acos__Ff(cosine);
    float amount = Greater(0.0f, Lesser(1.0f, 1.0f - Greater(0.0f, cosine)));
    vector3 axis = current.Cross(wanted);
    CTurn turn(axis, angle * (m_relativeBlend * amount));
    SetLength(offset, m_relativeDistance);
    vector3 position = turn * offset;
    position.y += m_relativeHeight;
    position += focus->m_position;
    return position;
}

// 0x80213BB0
void CFreeFollowCameraBehavior::MaintainVectorRelativeToFocusActor(const vector3& relative, float a, float b, float c) {
    m_keepsRelativeVector = 1;
    m_relativeVector = relative;
    m_relativeDistance = m_relativeVector.Length();
    m_relativeTurnSpeed = b;
    m_relativeBlend = a;
    m_relativeHeightRange = c;
    m_relativeHeight = 0.0f;
    if (!Normalize(m_relativeVector))
        m_relativeVector.Set(0.0f, 0.0f, 1.0f);
    m_relativeTurn = 0.0f;
}

// 0x80213D3C
void CFreeFollowCameraBehavior::MaintainLookatVectorRelativeToFocusActor(const vector3& relative) {
    m_keepsLookAtVector = 1;
    m_lookAtVector = relative;
    if (!Normalize(m_lookAtVector))
        m_lookAtVector.Set(0.0f, 0.0f, -1.0f);
}

// 0x80213E78: DesiredLookatMaintainingRelativeVector
vector3 CFreeFollowCameraBehavior::DesiredLookatMaintainingRelativeVector() {
    vector3 lookat;
    if (!GetThirdPersonCamera()->m_focusActor.Get()) {
        lookat = GetThirdPersonCamera()->LookAtPosition();
    } else {
        const CActor* focus = GetThirdPersonCamera()->m_focusActor.Get();
        vector3 direction = focus->WorldDirection(m_lookAtVector);
        SetLength(direction, 1.0f);
        lookat = direction;
        lookat += focus->m_position;
    }
    return lookat;
}

// 0x80214008: GenerateGeodesicFacePoints
void GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(const vector3& a, const vector3& b, const vector3& c, PointList& points, int depth) {
    vector3 ab1 = (b - a) / 3.0f + a;
    vector3 ab2 = (b - a) / 3.0f + ab1;
    vector3 bc1 = (c - b) / 3.0f + b;
    vector3 bc2 = (c - b) / 3.0f + bc1;
    vector3 ac1 = (c - a) / 3.0f + a;
    vector3 ac2 = (c - a) / 3.0f + ac1;
    vector3 center = (a + b + c) / 3.0f;
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, ab1);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, ab2);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, bc1);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, bc2);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, ac1);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, ac2);
    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, center);
    if (depth > 0) {
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(a, ab1, ac1, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(b, bc1, ab2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(c, ac2, bc2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, ab1, ab2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, ab2, bc1, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, bc1, bc2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, bc2, ac2, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, ac2, ac1, points, depth - 1);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(center, ac1, ab1, points, depth - 1);
    }
}

// 0x8021439C: GenerateGeodesicDomePoints
PointList& GenerateGeodesicDomePoints__Fv() {
    if (!hasGeneratedPoints_3400) {
        LocalPointList points;
        reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(&points, 1000);
        CTurn turn(vector3(0.0f, 1.0f, 0.0f), 2.09439516f);
        vector3 a(0.0f, 0.0f, 1.0f / x_cos__Ff(2.09439516f * 0.5f));
        vector3 b = turn * a;
        vector3 c = turn * b;
        push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, a);
        push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, b);
        push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&points, c);
        GenerateGeodesicFacePoints__FRC7vector3RC7vector3RC7vector3RQ25x_std46vector_7vector3_Q25x_std19allocator_7vector3__i(a, b, c, points, 2);
        float limit = x_cos__Ff(0.52359879f);
        vector3 up(0.0f, 1.0f, 0.0f);
        reserve__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FUi(&DomePoints(), points.size());
        for (unsigned int i = 0; i < points.size(); ++i) {
            float square = points[i].LengthSquared();
            if (square <= 1.0f) {
                vector3 direction(points[i].x, x_sqrt__Ff(1.0f - square), points[i].z);
                if (direction.Dot(up) < limit)
                    push_back__Q25x_std46vector_7vector3_Q25x_std19allocator_7vector3__FRC7vector3(&DomePoints(), direction);
            }
        }
        hasGeneratedPoints_3400 = 1;
    }
    return DomePoints();
}

// 0x802148B0: NewBruteForceOcclusionResolution
vector3 CFreeFollowCameraBehavior::NewBruteForceOcclusionResolution() {
    vector3 focus = GetThirdPersonCamera()->FocusActorPosition();
    float radius = Radius3();
    CCollisionSubspace space;
    space.Bounds().Set(focus, radius);
    space.SetActors(*m_level, kCollisionAvoidanceTypes);
    CCollision collision;
    vector3 camera = GetThirdPersonCamera()->m_position;
    PointList& points = GenerateGeodesicDomePoints__Fv();
    int casts = 0;
    clear__Q25x_std32vector_f_Q25x_std12allocator_f__Fv(&distanceToCamera_3559);
    reserve__Q25x_std32vector_f_Q25x_std12allocator_f__FUi(&distanceToCamera_3559, points.size());
    {
        vector3 offset = focus - camera;
        for (unsigned int i = 0; i < points.size(); ++i)
            push_back__Q25x_std32vector_f_Q25x_std12allocator_f__FRCf(&distanceToCamera_3559, (points[i] * radius + offset).LengthSquared());
        for (unsigned int i = 0; i < points.size() - 1; ++i) {
            float nearest = distanceToCamera_3559[i];
            for (unsigned int j = i + 1; j < points.size(); ++j) {
                float distance = distanceToCamera_3559[j];
                if (nearest > distance) {
                    distanceToCamera_3559[i] = distance;
                    distanceToCamera_3559[j] = nearest;
                    nearest = distance;
                    vector3 point = points[i];
                    points[i] = points[j];
                    points[j] = point;
                }
            }
        }
    }
    vector3 best = camera;
    float bestSquare = 0.0f;
    int clear = 0;
    for (unsigned int i = 0; i < points.size(); ++i) {
        vector3 offset = points[i] * radius;
        vector3 target = offset + focus;
        float square = radius * radius;
        ++casts;
        if (m_level->FindClosestBlockingCollisionFromSphere(collision, space, 0, kCollisionAvoidanceTypes, focus, offset, fCAMERA_VIRTUAL_COLL_RADIUS)) {
            target = collision.SourcePosition();
            square = (target - focus).LengthSquared();
            if (m_isShown) {
                xcolor lineColor(0, 255, 255);
            }
            if (square > bestSquare) {
                bestSquare = square;
                best = target;
            }
        } else {
            if (m_isShown) {
                xcolor lineColor(0, 255, 255);
            }
            ++casts;
            clear = !m_level->FindClosestBlockingCollisionFromSphere(collision, space, 0, kCollisionAvoidanceTypes, camera, target - camera, fCAMERA_VIRTUAL_COLL_RADIUS);
            if (square > bestSquare || clear) {
                bestSquare = square;
                best = target;
                if (clear)
                    break;
            }
        }
    }
    if (m_isShown) {
        xcolor color(255, 0, 255);
        char text[32];
        x_sprintf__FPcPCce(text, "RayCasts: %d", casts);
    }
    if (clear)
        return best;
    Place(this, best);
    Camera()->m_flags |= 4;
    Camera()->m_flags |= 8;
    return vector3(0.0f, 0.0f, 0.0f);
}

// Constants that no function here reads: they belong to functions that the original linker removed, and to the
// inline functions in x_debug.hpp. The same holds for the other unused lbl_ constants below.
extern const char lbl_8028A94C[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_8028A974[] = {0.0f, 0.0f};

// 0x80214F74: makes and destroys the globals above
void __sinit_FreeFollowCameraBehavior_cpp(int initialize, int priority) {
    if (priority == 65535) {
        if (initialize) {
            DomePoints().init();
            reinterpret_cast<x_std::vector<float>&>(distanceToCamera_3559).init();
            __ct__9BlockPoolFii(&s_FreeFollowCameraPool, 1824, 3);
        } else {
            __dt__9BlockPoolFv(&s_FreeFollowCameraPool, 2);
            fn_8022F88C(&distanceToCamera_3559, 2);
            DestroyPoints(DomePoints());
        }
    }
}

// 0x80215058: type of the behavior
const CActor::dynamic_cast_info_type* CFreeFollowCameraBehavior::dynamic_cast_info() const { return &m_dynamic_cast_info; }


// 0x80215064
CFreeFollowCameraBehavior::~CFreeFollowCameraBehavior() {}

// 0x802150D0
void CFreeFollowCameraBehavior::ZeroPreviousMovementsArray() {}

// 0x802150D4: starts to follow an actor too
int CFreeFollowCameraBehavior::AddActorToKeepInView(CActor* actor, int isAttenuated, int isKept, int c) {
    int added = 0;
    if (!actor->m_hasEnded) {
        ActorToFollowInfo* info = m_followed.Info(actor);
        if (!info) {
            info = m_followed.Add(actor);
            info->m_isEnding = 0;
            info->m_isAttenuated = isAttenuated;
            info->m_isKept = isKept;
            info->unknown8 = c;
            info->m_weight = 0.0f;
            info->m_position = actor->CameraTrackingPosition();
            added = 1;
        } else if (info->m_isEnding) {
            info->m_isEnding = 0;
            info->m_weight = 0.0f;
            info->m_position = actor->CameraTrackingPosition();
        }
        if (m_followed.size() == 1)
            m_desiredPullWeight = 1.0f;
    }
    return added;
}

// 0x802151DC: stops to follow an actor
int CFreeFollowCameraBehavior::RemoveActorToKeepInView(CActor* actor) {
    int removed = 0;
    if (m_followed.Has(actor)) {
        m_followed.Info(actor)->m_isEnding = 1;
        removed = 1;
    }
    if (m_followed.size() == 0)
        m_desiredPullWeight = 0.0f;
    return removed;
}

extern const float lbl_8028A988[] = {0.0f, 0.1f, 0.1f};

// 0x80215258: -1 selects the default
void CFreeFollowCameraBehavior::SetVerticalDifferenceRange(float a, float b) {
    if (a == -1.0f)
        a = FreeFollowCamBehParameters.m_distanceBelow;
    if (b == -1.0f)
        b = FreeFollowCamBehParameters.m_distanceAbove;
    m_desiredBelow = a;
    m_desiredAbove = b;
}

// 0x8021528C
void CFreeFollowCameraBehavior::SetVerticalDifferenceRangeOverride(float a, float b) {
    m_overrideBelow = a;
    m_overrideAbove = b;
}

// 0x80215298
void CFreeFollowCameraBehavior::SetDistanceBelowToBeginVerticalBlendSpeedRampUp(float a) {
    if (a == -1.0f)
        a = FreeFollowCamBehParameters.m_value44;
    m_rampBelow = a;
}

extern const float lbl_8028A99C = -1.0f;

// 0x802152B8
void CFreeFollowCameraBehavior::SetControlRadii(float a, float b, float c, float d) {
    if (a == -1.0f)
        a = FreeFollowCamBehParameters.m_radius1;
    if (b == -1.0f)
        b = FreeFollowCamBehParameters.m_radius2;
    if (c == -1.0f)
        c = FreeFollowCamBehParameters.m_radius3;
    if (d == -1.0f)
        d = FreeFollowCamBehParameters.m_radius4;
    m_desiredRadius1 = a;
    m_desiredRadius2 = b;
    m_desiredRadius3 = c;
    m_desiredRadius4 = d;
}

extern const float lbl_8028A9A4[] = {0.1f, -1.0f};

// 0x80215314: TurnOn
void CFreeFollowCameraBehavior::TurnOn() {
    CCameraBehavior::TurnOn();
    if (Camera())
        SetPosition(Camera()->m_position);
}

// 0x80215364
float CFreeFollowCameraBehavior::DesiredYCoordinate(float height, float) const {
    float result = height;
    if (m_hasFixedHeight)
        result = m_position.y;
    else
        result += (m_distanceBelow + m_distanceAbove) * 0.5f;
    return result + m_heightOffset;
}

// 0x802153A0: Setup
void CFreeFollowCameraBehavior::Setup() {
    CCameraBehavior::Setup();
    m_cone.level = m_level;
    m_cone.SetParameters(0.75f, 0, 3, 1);
    m_updateOrder = 126;
}

extern const float lbl_8028A9B4[] = {0.1f, -1.0f, 0.1f, 0.0f, 0.05f};

// 0x802153F8
void CFreeFollowCameraBehavior::SetPosition(const vector3& position) { CActor::SetPosition(position); }

// 0x80215418
void CFreeFollowCameraBehavior::FocusActorLanded() { m_lookAtBlendTime = 0.0f; }

extern const float lbl_8028A9CC[] = {0.0f, 1.0f, 0.0f};

// 0x80215428
int CFreeFollowCameraBehavior::JustFinishedUserInducedSpin() const { return m_lastYawSpeed != 0.0f && m_yawSpeed == 0.0f; }

extern const float lbl_8028A9DC[] = {0.0f, 0.02f, 0.0174532924f, 0.2f, 0.0f, 0.1f};

// 0x80215458: SetDesiredYaw
void CFreeFollowCameraBehavior::SetDesiredYaw(float yaw, unsigned int flags) {
    m_hasDesiredYaw = 1;
    m_desiredYaw = x_ModAngle__Ff(yaw);
    m_yawFlags = flags;
}

// 0x80215498
void CFreeFollowCameraBehavior::HaltMaintainingRelativeVector() {
    m_keepsRelativeVector = 0;
    Zero(m_relativeVector);
}

// 0x802154BC
void CFreeFollowCameraBehavior::HaltMaintainingLookatRelativeVector() {
    m_keepsLookAtVector = 0;
    Zero(m_lookAtVector);
    m_defaultLookAt = m_finalLookAt;
}

// 0x80215500
// Name INFERRED (not recovered): describes what the code does.
void CFreeFollowCameraBehavior::UpdateUserRadius() { FloatBlend__FffRffi(unknown1816, unknown1812, unknown1816, 0.1f, 1); }

// 0x8021553C
// Name INFERRED (not recovered): describes what the code does.
void CFreeFollowCameraBehavior::SetLookatYBlendOverride(float blend) { m_lookAtBlendOverride = blend; }

// 0x80215544
// Name INFERRED (not recovered): describes what the code does.
void CFreeFollowCameraBehavior::HandlePortalCrossed(CPortal*, CActor*) { m_escapeTime = m_occludedTime = 0.0f; }

extern const float lbl_8028AA04 = 0.0f;

// 0x80215558: operator new
// Name INFERRED (not recovered): describes what the code does.
void* CFreeFollowCameraBehavior::operator new(unsigned int) { return Allocate__9BlockPoolFv(&s_FreeFollowCameraPool); }

// 0x80215580: operator delete
// Name INFERRED (not recovered): describes what the code does.
void CFreeFollowCameraBehavior::operator delete(void* memory) { Free__9BlockPoolFPv(&s_FreeFollowCameraPool, memory); }

// 0x802155AC
void _GLOBAL__I_FreeFollowCameraBehavior_cpp() { __sinit_FreeFollowCameraBehavior_cpp(1, 65535); }

// 0x802155D8
void _GLOBAL__D_FreeFollowCameraBehavior_cpp() { __sinit_FreeFollowCameraBehavior_cpp(0, 65535); }

// INFERRED: nothing reads it; retail leaves room for it here
char lbl_8031F4D8[1320];
