// Vexx (GJXP51) - CThirdPersonCamera: the camera behind the player, with its passage through portals
// INFERRED: the file name, from the class.
// Range: 0x80119140 - 0x8011A498 (4952 bytes, 22 functions). Built with -mps-float.
//
// Owns .rodata 0x8026DB98-0x8026DBE8, so the constants of those functions must stay literals. The constants of the later functions are
// external: a string that no function here reads comes in between.
#pragma implementation "third_person_camera.hpp"
#include "game/camera_math.hpp"
#include "game/follow_camera_parameters.hpp"

static inline void SetIdentity(matrix4& t) {
    t.M[0][1] = t.M[0][2] = t.M[0][3] = t.M[1][0] = t.M[1][2] = t.M[1][3] = t.M[2][0] = t.M[2][1] = t.M[2][3] = t.M[3][0] = t.M[3][1] = t.M[3][2] = 0.0f;
    t.M[0][0] = t.M[1][1] = t.M[2][2] = t.M[3][3] = 1.0f;
}
inline vector3 operator*(const matrix4& t, const vector3& v) {
    return vector3(t.M[0][0] * v.x + t.M[1][0] * v.y + t.M[2][0] * v.z + t.M[3][0],
                   t.M[0][1] * v.x + t.M[1][1] * v.y + t.M[2][1] * v.z + t.M[3][1],
                   t.M[0][2] * v.x + t.M[1][2] * v.y + t.M[2][2] * v.z + t.M[3][2]);
}

class CPortal : public CActor {
public:
    matrix4 ToOtherSide() const { return m_toOtherSide; }
    matrix4 FromOtherSide() const { return m_fromOtherSide; }

    char unknown616[120];
    matrix4 m_toOtherSide;   // 736
    matrix4 m_fromOtherSide; // 800
    float m_yawChange;       // 864
};

extern "C" {
int x_irand__Fii(int low, int high);
float FloatCosBlend__Fffff(float from, float to, float time, float duration);
const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);
extern const CActor::dynamic_cast_info_type m_dynamic_cast_info__7CPortal;  // CPortal
void RemoveActorToMonitor__7CPortalFP6CActor(CActor* portal, CActor* camera);
}

static inline float PortalYaw(const CThirdPersonCamera* camera) {
    float yaw = 0.0f;
    if (camera->m_portal)
        yaw += camera->m_portal->m_yawChange;
    return yaw;
}
static inline bool CanTakeControl(const CThirdPersonCamera* camera) {
    bool result = false;
    if (camera->m_controlTime <= 0 || (camera->m_flags & 32))
        result = true;
    return result;
}

// Moves `position` along `offset` so that it gets there in `time` seconds, but not slower than 3 units per second
inline bool MoveBy(vector3& position, const vector3& offset, float time, float dt) {
    float distance = offset.Length();
    bool arrived = distance <= dt * 3.0f;
    if (!arrived)
        position += offset * (1.0f / distance * max__H1Zf_5x_stdRCX01T1_RCX01(3.0f, distance / time) * dt);
    return arrived;
}

// Moves the camera to the portal while the focus actor is on the other side: first to 5 units in front of it, then to 0.4 units
void CThirdPersonCamera::SetPositionWhenFocusActorThroughPortal(float dt) {
    float height = 0.0f;
    m_stateTime += dt;
    vector3 position = Position(this);
    switch (m_portalState) {
    case 0: {
        float time = 0.7f - m_stateTime;
        const float slowest = 3.0f; // the limit in MoveBy; retail's constants show that it was named here
        vector3 target = m_portal->UnscaledWorldPosition(vector3(0.0f, 0.0f, 5.0f));
        target.y += height;
        target.y = FocusActorPosition().y + 1.0f;
        if (time <= 0.001f || MoveBy(position, target - Position(this), time, dt)) {
            position = target;
            m_portalState = 1;
            m_stateTime = 0.0f;
        }
        break;
    }
    case 1: {
        float time = 0.6f - m_stateTime;
        const float slowest = 3.0f; // the limit in MoveBy; retail's constants show that it was named here
        vector3 target = m_portal->UnscaledWorldPosition(vector3(0.0f, 0.0f, 0.4f));
        target.y += height;
        target.y = FocusActorPosition().y + 1.0f;
        if (time <= 0.001f || MoveBy(position, target - Position(this), time, dt)) {
            position = target;
            m_portalState = 1;
        }
        break;
    }
    }
    m_flags |= 12;
    AddPosition(position, 1.0f, Priority(2), 1, "Portal");
    SetPriorityAttenuation(Priority(1), 0.0f);
}

void CThirdPersonCamera::HandlePortalCrossed(CPortal* portal, CActor* other) {
    SetLookAtPosition(portal->ToOtherSide() * LookAtPosition());
    ClearLookAtPositions();
    m_portal = 0;
    m_flags |= 28;
    ClearPositions();
    DoResetFollowCoordinates();
    SetupAdjustingForPortalSettlingState(*other);
}

void CThirdPersonCamera::AdvancePortalSettlingState(float dt) {
    if (m_settleTime > 0.0f) {
        m_settleTime -= dt;
        if (m_settleTime < 0.0f) {
            DoResetFollowCoordinates();
        } else {
            float part = FloatCosBlend__Fffff(0.0f, 1.0f, m_settleDuration - m_settleTime, m_settleDuration);
            vector3 movement = m_settleTo;
            movement -= m_settleFrom;
            movement *= part;
            vector3 position = m_settleFrom;
            position += movement;
            AddPosition(position, 1.0f, Priority(2), 1, "Portal");
            SetPriorityAttenuation(Priority(1), 0.0f);
            DoResetFollowCoordinates();
            m_flags |= 4;
        }
    }
}

void CThirdPersonCamera::ActorCrossedPortal(CActor* actor, CPortal* portal, CActor* other) {
    if (actor != this && m_focusActor.Get() == actor) {
        if (!m_portal) {
            m_portal = portal;
            vector3 offset = portal->UnscaledLocalPosition(Position(this));
            if (offset.z <= 0.1f)
                SetPosition(portal->UnscaledWorldPosition(vector3(0.0f, 0.0f, 4.0f)));
            offset = Position(this);
            offset -= Position(m_portal);
            m_portalDistance = offset.Length();
            m_portalState = 0;
            m_stateTime = 0.0f;
            m_portalTime = 0.0f;
            m_flags |= 4;
        } else {
            m_portal = 0;
            RemoveActorToMonitor__7CPortalFP6CActor(portal, this);
            CPortal* otherPortal = ActorCast<CPortal, &m_dynamic_cast_info__7CPortal>(other);
            if (otherPortal)
                RemoveActorToMonitor__7CPortalFP6CActor(otherPortal, this);
            FocusActorJustCameBackThroughPortal();
        }
    }
}

// The position of the focus actor, seen from this side of the portal
vector3 CThirdPersonCamera::FocusActorPosition() const {
    vector3 position(0.0f, 0.0f, 0.0f);
    if (m_focusActor.Get()) {
        position = Position(m_focusActor.Get());
        if (m_portal)
            position = FocusActorPortalUntransformMatrix() * position;
    }
    return position;
}

vector3 CThirdPersonCamera::FocusActorTrackingPosition() {
    vector3 position = LookAtPosition();
    if (m_focusActor.Get()) {
        position = m_focusActor.Get()->CameraTrackingPosition();
        if (m_portal)
            position = FocusActorPortalUntransformMatrix() * position;
    }
    position.y += m_height;
    return position;
}

matrix4 CThirdPersonCamera::FocusActorPortalUntransformMatrix() const {
    matrix4 result;
    SetIdentity(result);
    if (m_portal)
        result = m_portal->FromOtherSide();
    return result;
}

float CThirdPersonCamera::InputRotationAdjust() const {
    float yaw = 0.0f;
    if (m_yawActor) {
        yaw += m_yawActor->m_rotation.Angles().y;
        yaw += 3.14159265f;
    } else {
        yaw += m_rotation.Angles().y;
    }
    return yaw + PortalYaw(this);
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CThirdPersonCamera::m_dynamic_cast_info __attribute__((aligned(8))) = {&CBlendedCamera::m_dynamic_cast_info};

const CActor::dynamic_cast_info_type* CThirdPersonCamera::dynamic_cast_info() const { return &m_dynamic_cast_info; }

void CThirdPersonCamera::FocusActorJustCameBackThroughPortal() {}

void CThirdPersonCamera::SetMicrophoneActor(CActor*) {}

void CThirdPersonCamera::FollowMaintainRelativeVectorToFocusActor(vector3, float, float, float) {}

void CThirdPersonCamera::EndFollowMaintainRelativeVectorToFocusActor() {}

CThirdPersonCamera::CThirdPersonCamera(const char* name, const char* className, const char* geometryFileName) : CBlendedCamera(name, className, geometryFileName) {
    Initialize();
}

CThirdPersonCamera::~CThirdPersonCamera() {}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026DBE8[] = "Blocking on an async load for CRC=%x.\n";
}

void CThirdPersonCamera::Initialize() {
    m_focusActor.Link(0);
    m_height = 0.0f;
    m_portal = 0;
    SetAll(m_focusPosition, 0.0f);
    m_followFlags |= 2;
    m_settleDuration = 0.9f;
    m_yawActor = 0;
    m_portalState = 0;
    m_stateTime = 0.0f;
    m_settleTime = -1.0f;
}

void CThirdPersonCamera::SetFocusActor(CActor* actor, int moveNow) {
    m_focusActor.Link(actor);
    if (moveNow) {
        vector3 position = m_focusActor->BackwardInWorld();
        position *= FreeFollowCamBehParameters.m_radius2;
        position += Position(m_focusActor.operator->());
        SetPosition(position);
        ResetFollowCoordinates(1);
        SetLookAtPosition(m_focusActor->CameraTrackingPosition());
        m_flags |= 16;
    }
    m_height = 0.0f;
}

void CThirdPersonCamera::Setup() { CBlendedCamera::Setup(); }

void CThirdPersonCamera::Update(float dt) {
    if (m_portal) {
        ClearPositions();
        m_portalTime += dt;
        SetPositionWhenFocusActorThroughPortal(dt);
    }
    AdvancePortalSettlingState(dt);
    CBlendedCamera::Update(dt);
    if (m_followFlags & 1) {
        DoResetFollowCoordinates();
        m_followFlags &= ~1;
    }
    if (m_focusActor.Get())
        m_focusPosition = FocusActorPosition();
}

void CThirdPersonCamera::ResetFollowCoordinates(int now) {
    if (now)
        DoResetFollowCoordinates();
    else
        m_followFlags |= 1;
}

// No code of the game reads these
extern "C" {
extern const float lbl_8026DC20 = 0.0f;
}

void CThirdPersonCamera::SetupAdjustingForPortalSettlingState(const CActor& portal) {
    m_flags |= 4;
    m_settleFrom = Position(this);
    m_settleTime = m_settleDuration;
    float side;
    if (x_irand__Fii(0, 1) == 0)
        side = 1.0f;
    else
        side = -1.0f;
    vector3 offset(side * 0.7f, 0.0f, 0.8f);
    m_settleTo = portal.UnscaledWorldPosition(offset);
}

void CThirdPersonCamera::UserTakingControlOfCamera() {
    if (CanTakeControl(this)) {
        PutCameraInfluencersOnStandby();
        m_userControl = 1;
    }
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const float lbl_8026DC38 = 0.0f;
extern const char lbl_8026DC3C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026DC68[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026DC84[] = "Filename not saved in release builds.";
extern const float lbl_8026DCAC = 0.0f;
}
