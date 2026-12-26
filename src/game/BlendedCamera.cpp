// Vexx (GJXP51) - CBlendedCamera: a camera that blends the positions and look-at points that its behaviors ask for
// INFERRED: the file name, from the class.
// Range: 0x80113518 - 0x80115CAC (10132 bytes, 34 functions). Built with -mps-float.
#pragma implementation "blended_camera.hpp"
#include "game/camera_core.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_8026D268[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026D294[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026D2B0[] = "Filename not saved in release builds.";
extern const char lbl_8026D2D8[] = "BlendedCamera";
}

// Walks the actors of a level.
class CActorIterator;
extern "C" void __pp__Q210CActorTree14CConstIteratorFv(CActorIterator* self);
class CActorIterator {
public:
    CActorIterator(const CLevel* level) {
        CActorSiblings* actors = reinterpret_cast<CActorSiblings*>(level->m_actors);
        m_actor = actors->m_count != 0 ? actors->m_first : 0;
    }
    bool HasMore() const { return m_actor != 0; }
    CActor* operator*() const { return m_actor; }
    void operator++() { __pp__Q210CActorTree14CConstIteratorFv(this); }

    CActor* m_actor;
};

inline void* operator new(unsigned int, void* place) { return place; }
inline void* operator new[](unsigned int, void* place) { return place; }

extern "C" {
extern unsigned char m_OldNonCollidingFlags__14CBlendedCamera;       // face flags of the octree before EnableNoCameraCollisionFaceFlags()
extern float fCAMERA_VIRTUAL_COLL_RADIUS;               // radius of the camera

float x_1oversqrt__Ff(float);
float x_acos__Ff(float);
float x_ModAngle__Ff(float);
char* x_strcpy__FPcPCc(char* to, const char* from);
void ENG_GetResolution__FRiRi(int& width, int& height);
void GetXFOV__C4viewRf(const void* view, float& angle);
void SetXFOV__4viewf(void* view, float angle);
void Pivot__4viewFQ24view6systemQ24view4axisf(void* view, int a, int b);
void SetMass__13CBasicPhysicsFf(CBasicPhysics* self, float mass);
int Setup__20CCosineInterpolationFfff(CCosineInterpolation* self, float from, float to, float duration);
vector3 LinearVector3Blend__FRC7vector3RC7vector3fi(float part, const vector3& from, const vector3& to, int steps); // blend of two vectors

}

inline float Dot(const vector3& a, const vector3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float Absolute(float value) { return value < 0.0f ? -value : value; }

inline void ResetMotion(CBlendedCamera* self) {
    self->unknown1744 = 0;
    SetAll(self->m_motion, 0.0f);
}
inline float PositionWeight(const CBlendedCamera* self, const CCameraPoint& point) {
    float weight = point.m_weight;
    if (point.m_priority == 1)
        weight *= self->m_positionWeights[0];
    else if (point.m_priority == 2)
        weight *= self->m_positionWeights[1];
    else if (point.m_priority == 3)
        weight *= self->m_positionWeights[2];
    return weight;
}
inline float LookAtWeight(const CBlendedCamera* self, const CCameraPoint& point) {
    float weight = point.m_weight;
    if (point.m_priority == 1)
        weight *= self->m_lookAtWeights[0];
    else if (point.m_priority == 2)
        weight *= self->m_lookAtWeights[1];
    return weight;
}

// Not read by any code
extern "C" const float lbl_8026D2E8 = 0.0f;

CBlendedCamera::CBlendedCamera(const char* name, const char* className, const char* geometryFileName)
    : CCamera(name, className, geometryFileName), m_positions(CCameraPoints::Allocator()), m_lookAts(CCameraPoints::Allocator()) {
    m_velocity.Set(0.0f, 0.0f, 0.0f);
    Initialize();
}

void CBlendedCamera::Initialize() {
    SetPosition(vector3(0.0f, 10.0f, -10.0f));
    SetLookAtPosition(vector3(0.0f, 0.0f, 0.0f));
    m_userControl = 0;
    m_previousPosition = Position(this);
    m_previousLookAt = LookAtPosition();
    SetAll(m_lookAtVelocity, 0.0f);
    m_updateTime = 0.0f;
    m_softLookAtTime = 0.0f;
    m_positions.reserve(5);
    m_lookAts.reserve(5);
    m_hasForcedPosition = 0;
    m_hasForcedLookAt = 0;
    m_positionWeights[0] = 1.0f;
    m_positionWeights[1] = 1.0f;
    m_positionWeights[2] = 1.0f;
    m_lookAtWeights[0] = 1.0f;
    m_lookAtWeights[1] = 1.0f;
    m_lookAtWeights[2] = 1.0f;
    SetAll(m_lookAt, 0.0f);
    m_controlTime = 0;
    m_yaw = 0.0f;
    m_flags = 0;
    Setup__20CCosineInterpolationFfff(&m_yawBlend, 0.0f, 0.0f, 0.0f);
    GetXFOV__C4viewRf(View(), m_defaultFov);
    Setup__20CCosineInterpolationFfff(&m_fovBlend, m_defaultFov, m_defaultFov, 0.0f);
    m_isLookAtFrozen = 0;
    ZeroPreviousLookAtMovementsArray();
    unknown1424 = 0;
    m_hasNewPosition = 0;
    m_hadNewPosition = 0;
    m_hasNewLookAt = 0;
    m_hadNewLookAt = 0;
    m_stiffness = 20.0f;
    m_damping = x_sqrt__Ff(20.0f) * 1.1f;
    ResetMotion(this);
    ResetMotion(this);
    SetAll(m_velocity, 0.0f);
    m_lastTarget = Position(this);
    SetCollision(fCAMERA_VIRTUAL_COLL_RADIUS, 0);
    m_collision->AddSphereParts(1, 0.0f);
    CCollisionPart* part = m_collision->m_parts[0];
    part->SetRadius(fCAMERA_VIRTUAL_COLL_RADIUS);
    part->m_info.m_position = vector3(0.0f, 0.0f, 0.0f);
    part->m_isSolid = 1;
    part->m_isActive = 1;
    AddPhysics();
    SetMass__13CBasicPhysicsFf(m_physics, 10.0f);
    m_physics->m_gravity = 0.0f;
    m_physics->m_friction = 0.0f;
    m_physics->m_elasticity = 0.1f;
    m_collidesWith = _g_Game->m_cameraSettings->m_collisionMask | 258;
}

void CBlendedCamera::Setup() {
    CActor::Setup();
    m_updateOrder = 127;
    m_settings &= ~0x3C;
    RemovePublicSetting(PublicSettingType(0x8000));
    m_stiffness = _g_Game->m_cameraSettings->m_stiffness;
    m_damping = _g_Game->m_cameraSettings->m_damping;
    m_lastTarget = Position(this);
}

// The average of the wanted positions, moved by their weights
vector3 CBlendedCamera::GetNextPosition() {
    vector3 result;
    vector3 average(0.0f, 0.0f, 0.0f);
    int size = m_positions.size();
    if (size == 0)
        return m_position;
    if (size == 1)
        return m_positions[0].m_position;
    unsigned int i;
    int count = 0;
    for (i = 0; i < m_positions.size(); i++) {
        if (m_positions[i].m_total != 0.0f) {
            average += m_positions[i].m_position;
            count++;
        }
    }
    average *= 1.0f / count;
    result = average;
    if (count > 1) {
        for (i = 0; i < m_positions.size(); i++) {
            float weight = PositionWeight(this, m_positions[i]);
            if (weight != 0.0f) {
                vector3 offset, spare;
                offset = m_positions[i].m_position;
                offset.x = (offset.x - average.x) * weight;
                offset.y = (offset.y - average.y) * weight;
                offset.z = (offset.z - average.z) * weight;
                result += offset;
            }
        }
    }
    return result;
}

extern "C" const char lbl_8026D31C[] = "UnSpec.";

// The average of the wanted look-at points, moved by their weights
vector3 CBlendedCamera::GetNextLookAtPosition() {
    vector3 result;
    vector3 average(0.0f, 0.0f, 0.0f);
    unsigned int size = m_lookAts.size();
    if (size == 0)
        return m_lookAt;
    if (size == 1)
        return m_lookAts[0].m_position;
    unsigned int i;
    int count = 0;
    for (i = 0; i < size; i++) {
        if (m_lookAts[i].m_total != 0.0f) {
            average += m_lookAts[i].m_position;
            count++;
        }
    }
    average.x /= count;
    average.y /= count;
    average.z /= count;
    result = average;
    for (i = 0; i < m_lookAts.size(); i++) {
        float weight = m_lookAts[i].m_total;
        if (weight != 0.0f) {
            vector3 offset = m_lookAts[i].m_position;
            offset.x = (offset.x - average.x) * weight;
            offset.y = (offset.y - average.y) * weight;
            offset.z = (offset.z - average.z) * weight;
            result += offset;
        }
    }
    return result;
}

void CBlendedCamera::SetLookAtPosition(const vector3& position) {
    m_lookAt = position;
    vector3 direction = m_lookAt;
    direction -= Position(this);
    if (!Normalize(direction))
        direction.z = -1.0f;
    direction.z = -direction.z;
    float pitch = Pitch(direction);
    SetRotations(pitch, -Heading(direction), 0.0f);
    RecomputeMatrices(0);
    SetLookAtPoint(position);
}

// The place of a point on the screen: 0 in the middle, 1 at the border of the wanted part of the screen
void CBlendedCamera::NormalizedScreenCoordinates(const vector3& point, float* x, float* y, float partX, float partY) {
    vector3 local;
    vector3 forward(0.0f, 0.0f, -1.0f);
    vector3 horizontal, vertical;
    int width, height;
    ENG_GetResolution__FRiRi(width, height);
    float ratio = (float)height / (float)width;
    float angleX;
    GetXFOV__C4viewRf(View(), angleX);
    float angleY = angleX * ratio;
    angleX = angleX * 0.5f * partX;
    angleY *= 0.5f;
    angleY *= partY;
    if (x)
        *x = 0.0f;
    if (y)
        *y = 0.0f;
    local = LocalPosition(point);
    if (x) {
        if (local.x != 0.0f || local.z != 0.0f) {
            horizontal = local;
            horizontal.y = 0.0f;
            Normalize(horizontal);
            float angle = x_acos__Ff(Dot(forward, horizontal));
            if (Absolute(angle) > angleX)
                *x = 1.0f;
            else
                *x = angle / angleX;
        } else {
            *x = 0.0f;
        }
    }
    if (y) {
        vertical = local;
        vertical.x = 0.0f;
        Normalize(vertical);
        float angle = x_acos__Ff(Dot(forward, vertical));
        if (angle > angleY)
            *y = 1.0f;
        else
            *y = angle / angleY;
        if (vertical.y < 0.0f)
            *y = -*y;
    }
}

inline vector3 BlendedPosition(CBlendedCamera* self) {
    vector3 position;
    position = self->GetNextPosition();
    return position;
}

// Moves to the blended position with a spring.
void CBlendedCamera::DoNextPosition(float dt) {
    vector3 oldPosition = Position(this);
    if (!HasFlag(1)) {
        vector3 target = BlendedPosition(this);
        vector3 next;
        next = target;
        if (!HasFlag(8)) {
            if (dt != 0.0f) {
                int mode = m_userControl;
                if (m_flags & 64)
                    mode = 1;
                switch (mode) {
                case 0:
                default: {
                    vector3 offset = target - Position(this);
                    vector3 acceleration = offset * m_stiffness - m_velocity * m_damping;
                    m_velocity += acceleration * dt;
                    next = m_velocity * dt + Position(this);
                    if (m_motion.Length() / dt < 0.1f && offset.Length() > 2.0f && !m_hadNewPosition)
                        SetCollides(0);
                    break;
                }
                case 1: {
                    float rate = 1.0f / dt;
                    vector3 offset = target - Position(this);
                    vector3 targetVelocity = (target - m_lastTarget) * rate;
                    vector3 difference = targetVelocity - m_velocity;
                    vector3 acceleration = offset * m_stiffness + difference * 25.0f;
                    m_velocity += acceleration * dt;
                    next = m_velocity * dt + Position(this);
                    if (m_motion.Length() / dt < 0.1f && offset.Length() > 2.0f && !m_hadNewPosition)
                        SetCollides(0);
                    break;
                }
                }
                m_lastTarget = target;
            }
            unknown1744 = 0;
            Move(next - Position(this), static_cast<CCollisionSubspace*>(0), 0);
        } else {
            SetPosition(target);
            SetAll(m_velocity, 0.0f);
            m_lastTarget = target;
        }
    }
    m_motion = Position(this);
    m_motion -= oldPosition;
    m_positions.clear();
}

void CBlendedCamera::DoNextLookAtPosition(float dt) {
    m_previousLookAt = LookAtPosition();
    if (!IsLookAtFrozen()) {
        vector3 point = GetNextLookAtPosition();
        vector3 target = point;
        if (!HasFlag(16)) {
            if (m_softLookAtTime > 0.0f)
                point = LinearVector3Blend__FRC7vector3RC7vector3fi(0.07f, m_previousLookAt, point, 1);
            target = AverageRecentLookAtMovements(point, dt);
        } else {
            ZeroPreviousLookAtMovementsArray();
        }
        SetLookAtPosition(target);
    }
    m_lookAts.clear();
    if (dt > 0.0f)
        m_lookAtVelocity = (LookAtPosition() - m_previousLookAt) * (1.0f / dt);
}

void CBlendedCamera::Update(float dt) {
    EnableNoCameraCollisionFaceFlags();
    for (unsigned int i = 0; i < m_positions.size(); i++)
        m_positions[i].m_total = PositionWeight(this, m_positions[i]);
    for (unsigned int i = 0; i < m_lookAts.size(); i++)
        m_lookAts[i].m_total = LookAtWeight(this, m_lookAts[i]);
    if (HasFlag(4) || HasFlag(2))
        SetCollides(0);
    else
        SetCollides(1);
    DoNextPosition(dt);
    DoNextLookAtPosition(dt);
    m_flags &= ~0x1C;
    m_flags &= ~0x40;
    m_positionWeights[0] = 1.0f;
    m_positionWeights[1] = 1.0f;
    m_positionWeights[2] = 1.0f;
    m_lookAtWeights[0] = 1.0f;
    m_lookAtWeights[1] = 1.0f;
    m_lookAtWeights[2] = 1.0f;
    CCamera::Update(dt);
    UpdateCurrentXFOV(dt);
    UpdateCurrentRoll(dt);
    ApplyCurrentRoll();
    m_updateTime = dt;
    m_hadNewPosition = m_hasNewPosition;
    m_hasNewPosition = 0;
    m_hadNewLookAt = m_hasNewLookAt;
    m_hasNewLookAt = 0;
    m_hasForcedPosition = 0;
    m_hasForcedLookAt = 0;
    m_softLookAtTime -= dt;
    DisableNoCameraCollisionFaceFlags();
    m_controlTime = 0;
}

// Makes the step to a new look-at point smaller: the average with the last three steps, and slower for a slow point.
vector3 CBlendedCamera::AverageRecentLookAtMovements(const vector3& point, float dt) {
    static const float kFullSpeed = 3.0f;
    float height = point.y;
    vector3 offset = point;
    offset -= LookAtPosition();
    const int number = (int)(m_level->m_frame % 3u);
    vector3 change = point;
    change -= m_lastLookAt;
    float speed = change.Length();
    if (dt != 0.0f)
        speed *= 1.0f / dt;
    float part = speed / kFullSpeed;
    part = Largest(0.25f, part);
    part = Smallest(part, 1.0f);
    vector3 sum(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < 3; i++)
        sum += m_lookAtSteps[i];
    vector3 step = sum;
    step += offset;
    Divide(step, 4.0f);
    step *= part;
    if (step.LengthSquared() > offset.LengthSquared())
        step = offset;
    m_lookAtSteps[number] = step;
    vector3 result = LookAtPosition();
    result += step;
    result.y = height;
    m_lastLookAt = point;
    return result;
}

// Turns off the behaviors with cinematic priority
void CBlendedCamera::PutCameraInfluencersOnStandby() {
    for (CActorIterator it(m_level); it.HasMore(); ++it) {
        CCameraBehavior* behavior = ActorCast<CCameraBehavior, &CCameraBehavior::m_dynamic_cast_info>(*it);
        if (behavior && behavior->IsScriptedBehavior() && behavior->m_isOn)
            behavior->PutOnStandby();
    }
}

// Lets the behaviors that wait turn on again
void CBlendedCamera::HandleUserInducedMovementEnding() {
    m_userControl = 0;
    for (CActorIterator it(m_level); it.HasMore(); ++it) {
        CCameraBehavior* behavior = ActorCast<CCameraBehavior, &CCameraBehavior::m_dynamic_cast_info>(*it);
        if (behavior && behavior->IsScriptedBehavior() && behavior->IsWaiting())
            behavior->HandleUserControlEnds();
    }
}

// Not read by any code
extern "C" const char lbl_8026D39C[] = "Blocking on an async load for CRC=%x.\n";

float CBlendedCamera::CurrentRoll() const { return m_yaw; }

void CBlendedCamera::UserTakingControlOfCamera() {}

CActor::dynamic_cast_info_type CBlendedCamera::m_dynamic_cast_info = {&CCamera::m_dynamic_cast_info};

// The settings of the blended camera. The code has their values as constants; only the face flags are read.
extern "C" {
float fMAX_POSITION_BLEND = 1.0f;
float fMIN_POSITION_BLEND = 0.01f;
float fMAX_LOOKAT_BLEND = 0.5f;
float fMIN_LOOKAT_BLEND = 0.01f;
float fPOSITION_BLEND_RAMP_UP_TIME = 2.0f;
float fLOOKAT_BLEND_RAMP_UP_TIME = 2.0f;
unsigned char m_OldNonCollidingFlags__14CBlendedCamera = 0;
int kMAX_BLENDED_CAMERA_POSITIONS = 64;
float fMIN_WAYPOINT_SEPARATION = 0.02f;
float fDISTANCE_ERROR_GAIN = 9.0f;
float fTARGET_SPLINE_LENGTH = 0.5f;
int lbl_802A63B8 = 1;
}

const CActor::dynamic_cast_info_type* CBlendedCamera::dynamic_cast_info() const { return &m_dynamic_cast_info; }

void CBlendedCamera::SetCameraPosition(vector3 position) { SetPosition(position); }

CBlendedCamera::~CBlendedCamera() {}

void CBlendedCamera::Render() { CActor::Render(); }

void CBlendedCamera::AddPosition(const vector3& position, float weight, ePositionPriority priority, int isNew, char* name) {
    if (!Ignores(isNew)) {
        m_positions.push_back(CCameraPoint(position, weight, priority));
        if (isNew)
            m_hasNewPosition = 1;
        if (priority == 4)
            m_hasForcedPosition = 1;
    }
}

void CBlendedCamera::ClearPositions() { m_positions.clear(); }

void CBlendedCamera::AddLookAtPosition(const vector3& position, float weight, ePositionPriority priority, int isNew, const char* name) {
    if (!Ignores(isNew)) {
        m_lookAts.push_back(CCameraPoint(position, weight, priority));
        if (name)
            x_strcpy__FPcPCc(m_lookAts[m_lookAts.size() - 1].m_name, name);
        else
            x_strcpy__FPcPCc(m_lookAts[m_lookAts.size() - 1].m_name, lbl_8026D31C);
        if (isNew)
            m_hasNewLookAt = 1;
        if (priority == 4)
            m_hasForcedLookAt = 1;
    }
}

void CBlendedCamera::ClearLookAtPositions() { m_lookAts.clear(); }

// Limits the weight of the positions with a priority.
void CBlendedCamera::SetPriorityAttenuation(ePositionPriority priority, float weight) {
    if (priority == 1)
        m_positionWeights[0] = Smallest(m_positionWeights[0], weight);
    else if (priority == 2)
        m_positionWeights[1] = Smallest(m_positionWeights[1], weight);
    else if (priority == 3)
        m_positionWeights[2] = Smallest(m_positionWeights[2], weight);
}

void CBlendedCamera::SetLookAtPriorityAttenuation(ePositionPriority priority, float weight) {
    if (priority == 1)
        m_lookAtWeights[0] *= weight;
    else if (priority == 2)
        m_lookAtWeights[1] *= weight;
    else if (priority == 3)
        m_lookAtWeights[2] = Smallest(m_lookAtWeights[2], weight);
}

void CBlendedCamera::ToggleLockedState() {
    if (m_flags & 1)
        m_flags &= ~1;
    else
        m_flags |= 1;
}

void CBlendedCamera::ApplyCurrentRoll() {
    if (!IsLookAtFrozen()) {
        void* view = View();
        CurrentRoll();
        Pivot__4viewFQ24view6systemQ24view4axisf(view, 1, 2);
    }
}

void CBlendedCamera::UpdateCurrentRoll(float dt) {
    if (!m_yawBlend.IsOver()) {
        m_yawBlend.Update(dt);
        m_yaw = x_ModAngle__Ff(m_yawBlend.m_value);
    }
}

// Turns to a side by an angle, in some time.
void CBlendedCamera::SetupRoll(float angle, eRollDirectionType side, float time) {
    switch (side) {
    case 0:
        Setup__20CCosineInterpolationFfff(&m_yawBlend, m_yaw, m_yaw - angle, time);
        break;
    case 1:
        Setup__20CCosineInterpolationFfff(&m_yawBlend, m_yaw, m_yaw + angle, time);
        break;
    }
}

void CBlendedCamera::UpdateCurrentXFOV(float dt) {
    m_fovBlend.Update(dt);
    float angle;
    GetXFOV__C4viewRf(View(), angle);
    if (m_fovBlend.m_value != angle)
        SetXFOV__4viewf(View(), m_fovBlend.m_value);
}

// Goes to a view angle in degrees; -1 is the default.
void CBlendedCamera::SetupXFOVChange(float angle, float time) {
    float current;
    GetXFOV__C4viewRf(View(), current);
    if (angle == -1.0f)
        angle = m_defaultFov;
    else
        angle *= 0.017453292f;
    Setup__20CCosineInterpolationFfff(&m_fovBlend, current, angle, time);
}

// Forgets the last steps of the look-at point.
void CBlendedCamera::ZeroPreviousLookAtMovementsArray() {
    for (int i = 0; i < 3; i++)
        SetAll(m_lookAtSteps[i], 0.0f);
    m_lastLookAt = LookAtPosition();
}

void CBlendedCamera::EnableNoCameraCollisionFaceFlags() {
    m_OldNonCollidingFlags__14CBlendedCamera = NonCollidingFaceFlags__15CollisionOctreev();
    SetNonCollidingFaceFlags__15CollisionOctreeUc(m_OldNonCollidingFlags__14CBlendedCamera | _g_Game->m_cameraSettings->m_noCollisionFaceFlags);
}

void CBlendedCamera::DisableNoCameraCollisionFaceFlags() { SetNonCollidingFaceFlags__15CollisionOctreeUc(m_OldNonCollidingFlags__14CBlendedCamera); }

// While it is locked, the camera ignores new wishes.
void CBlendedCamera::SetIgnoreInfluencers(int isLocked) {
    if (isLocked)
        m_flags |= 32;
    else
        m_flags &= ~32;
}

void CBlendedCamera::HandleCollisionToActor(CActor&, CCollision&, CCollisionResponse&) { unknown1744++; }
