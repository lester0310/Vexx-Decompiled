// Vexx (GJXP51) - CCameraBehavior: the base of the behaviors that move the camera or its view while they are on
// INFERRED: the file name, from the class.
// Range: 0x80115CAC - 0x80117064 (5048 bytes, 28 functions). Built with -mps-float.
#pragma implementation "camera_behavior.hpp"
#include "game/camera_core.hpp"

#include "game/collision_record.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026D3D0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026D3FC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026D418[] = "Filename not saved in release builds.";
}

// CPendingLinkEvents
struct PendingEvents {
    bool IsEmpty() const { return last <= first; }

    int allocator;
    void** first;
    void** last;
};

struct CColor {
    unsigned char r, g, b, a;

    CColor(unsigned char r_, unsigned char g_, unsigned char b_, unsigned char a_) {
        a = a_;
        r = r_;
        g = g_;
        b = b_;
    }
};

extern "C" {
extern unsigned char m_OldNonCollidingFlags__15CCameraBehavior;  // face flags of the octree before EnableNoCameraCollisionFaceFlags()

void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
int Setup__20CCosineInterpolationFfff(CCosineInterpolation* self, float from, float to, float duration);
void __dt__6CActorFv(CActor* self, int flags);
extern const void* const __vt__15CCameraBehavior[];
}

// Keeps a value between 0 and 1.
inline void LimitToOne(float& value) {
    value = Smallest(value, 1.0f);
    value = Largest(value, 0.0f);
}

inline vector3 Cross(const vector3& a, const vector3& b) {
    return vector3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

inline int HasFocusActor(const CThirdPersonCamera* camera) {
    if (camera->m_focusActor.Get())
        return 1;
    return 0;
}

inline CBlendedCamera* BlendedCamera(const CCameraBehavior* self) {
    CBlendedCamera* camera = 0;
    if (self->m_level)
        camera = ActorCast<CBlendedCamera, &CBlendedCamera::m_dynamic_cast_info>(self->m_level->Camera(0));
    return camera;
}

// Not read by any code
extern "C" const float lbl_8026D440 = 0.0f;

extern "C" const CProperty MemberProperties__15CCameraBehavior[] = {
    {"MaxStrength", 13, 616, 0},
    {"TimeToReachMaxStrength", 13, 620, 0},
    {"TimeToTurnOff", 13, 624, 0},
    {"AffectsTarget", 8, 656, 0},
    {"PlayerCameraHorzOffset", 13, 700, 0},
    {"PlayerCameraVertOffset", 13, 704, 0},
    {"PreventUserCameraControl", 8, 708, 0},
    {"TurnBackOnCountdown", 13, 696, 0},
    {"CinematicPriority", 8, 712, 0},
    {"CamCollisionWhileActive", 8, 716, 0},
    {0, 0, 0, 0},
};

// Starts to turn off. The strength goes down in the time of TimeToTurnOff.
void CCameraBehavior::CameraBehaviorTurnOff() {
    m_flags &= ~2;
    if (Camera() && !m_blend.EndsAtZero()) {
        bool isFull = true;
        if (Weight() < 1.0f)
            isFull = false;
        if (m_timeToTurnOff < 0.0f) {
            Setup__20CCosineInterpolationFfff(&m_blend, Strength(), 0.0f, 0.0f);
            m_strength = 0.0f;
            if (m_affectsTarget)
                Camera()->m_flags |= 16;
            else
                Camera()->m_flags |= 8;
        } else {
            Setup__20CCosineInterpolationFfff(&m_blend, Strength(), 0.0f, m_timeToTurnOff);
            if (!m_affectsTarget || ShouldGenerateSuggestedPosition()) {
                CThirdPersonCamera* camera = GetThirdPersonCamera();
                if (camera) {
                    camera->ResetFollowCoordinates(1);
                    if (!isFull) {
                        m_flags |= 4;
                        m_lastCameraPosition = ::Position(Camera());
                    }
                }
            }
        }
    }
}

CThirdPersonCamera* CCameraBehavior::GetThirdPersonCamera() const {
    return ActorCast<CThirdPersonCamera, &CThirdPersonCamera::m_dynamic_cast_info>(BlendedCamera(this));
}

inline float Zero() { return 0.0f; }

// A position behind the focus actor, on the line from this behavior, that the properties PlayerCameraHorzOffset and
// PlayerCameraVertOffset set.
vector3 CCameraBehavior::SuggestedPosition() const {
    CThirdPersonCamera* camera = GetThirdPersonCamera();
    vector3 focus = camera->FocusActorPosition();
    vector3 away = focus;
    away -= ::Position(this);
    SetLength(away, m_horizontalOffset);
    vector3 position = away;
    position += focus;
    vector3 up(Zero(), 1.0f, 0.0f);
    vector3 side = Cross(away, up);
    vector3 above = Cross(side, away);
    SetLength(above, m_verticalOffset);
    vector3 wanted = position;
    wanted += above;
    vector3 result = wanted;
    vector3 start = focus;
    vector3 motion = result;
    motion -= start;
    const_cast<CCameraBehavior*>(this)->EnableNoCameraCollisionFaceFlags();
    CCollision collision;
    if (m_level->FindClosestBlockingCollisionFromSphere(collision, camera->m_focusActor.Get(), 258, start, motion, 0.1f))
        result = collision.SourcePosition();
    const_cast<CCameraBehavior*>(this)->DisableNoCameraCollisionFaceFlags();
    return result;
}

void CCameraBehavior::AddPositionToCamera(const vector3& wanted, CBlendedCamera::ePositionPriority priority, int a, char* name) {
    vector3 position = wanted;
    if (m_flags & 4)
        position = m_lastCameraPosition;
    BlendedCamera(this)->AddPosition(position, Weight(), priority, a, name);
}

// Not read by any code
extern "C" const float lbl_8026D5D8 = 0.0f;

// Turns a point around a centre, at the same distance.
vector3 CCameraBehavior::RotateAboutPosition(const vector3& point, const vector3& centre, const float& angle) const {
    vector3 position = point;
    position -= centre;
    float distance = position.Length();
    float sine, cosine;
    x_sincos__FfRfRf(angle, sine, cosine);
    RotateY(position, sine, cosine);
    SetLength(position, distance);
    position += centre;
    return position;
}

// Not read by any code
extern "C" const float lbl_8026D5E0 = 57.295776f;
extern "C" const float lbl_8026D5E4 = -60.0f;
extern "C" const float lbl_8026D5E8 = 0.0f;
extern "C" const float lbl_8026D5EC = 80.0f;
extern "C" const float lbl_8026D5F0 = 1.0f;
extern "C" const float lbl_8026D5F4 = 0.5f;

void CCameraBehavior::Update(float dt) {
    if (m_flags & 2)
        CameraBehaviorTurnOff();
    if (m_flags & 8) {
        m_flags &= ~8;
        if (BlendedCamera(this)) {
            if (m_affectsTarget)
                BlendedCamera(this)->m_flags |= 16;
            else
                BlendedCamera(this)->m_flags |= 8;
        }
    }
    int none = 0;
    m_strength = m_blend.Update(dt);
    LimitToOne(m_strength);
    CActor::Update(dt);
    m_updateNumber = m_level->m_frame;
    if (m_isShown)
        CColor color(none, 255, none, 255);
    if (IsInactive()) {
        if (!m_pendingLinkEvents || reinterpret_cast<PendingEvents*>(m_pendingLinkEvents)->IsEmpty()) {
            if (!IsWaiting()) {
                AddPublicSetting(PublicSettingType(0x4000));
                RemovePublicSetting(PublicSettingType(0x80000));
            }
        }
    }
    if (BlendedCamera(this) && m_preventsUserControl)
        BlendedCamera(this)->m_controlTime++;
    UpdateStandbyState(dt);
}

extern "C" const CActor::dynamic_cast_info_type m_dynamic_cast_info__6CActor;
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CCameraBehavior::m_dynamic_cast_info __attribute__((aligned(8))) = {&m_dynamic_cast_info__6CActor};

// The settings of the cameras. The other cameras read two of them; nothing reads the others, whose names are unknown.
extern "C" {
unsigned char m_OldNonCollidingFlags__15CCameraBehavior = 0;
float lbl_802A63C8 = 0.25f;
float lbl_802A63CC = 80.0f;
float lbl_802A63D0 = -60.0f;
float fCAMERA_VIRTUAL_COLL_RADIUS = 0.15f;
float lbl_802A63D8 = 0.23f;
float lbl_802A63DC = 0.004f;
float lbl_802A63E0 = 10.0f;
float lbl_802A63E4 = 10.0f;
float lbl_802A63E8 = 0.5f;
float lbl_802A63EC = 1.25f;
float lbl_802A63F0 = 1.0f;
float lbl_802A63F4 = 0.1f;
float lbl_802A63F8 = 0.025f;
float lbl_802A63FC = 0.0f;
float lbl_802A6400 = 1.0f;
float lbl_802A6404 = -0.75f;
float lbl_802A6408 = -2.5f;
float lbl_802A640C = 1.0f;
float lbl_802A6410 = 0.8f;
float lbl_802A6414 = 0.05f;
float lbl_802A6418 = 1.75f;
float lbl_802A641C = 180.0f;
float lbl_802A6420 = 180.0f;
float lbl_802A6424 = 0.05f;
float lbl_802A6428 = 0.05f;
float lbl_802A642C = 0.5f;
float lbl_802A6430 = 1.4f;
float lbl_802A6434 = 1.5f;
float fCAMERA_INPUT_DRIVEN_SPIN_YAW_DELTA_PER_SECOND = 160.0f;
float lbl_802A643C = 45.0f;
float lbl_802A6440 = 0.1f;
}

const CActor::dynamic_cast_info_type* CCameraBehavior::dynamic_cast_info() const { return &m_dynamic_cast_info; }

// The separate copy of the inline destructor
extern "C" void __dt__15CCameraBehaviorFv(CCameraBehavior* self, int flags) {
    *reinterpret_cast<const void* const**>(reinterpret_cast<char*>(self) + 608) = __vt__15CCameraBehavior;
    __dt__6CActorFv(self, flags);
}

float CCameraBehavior::Strength() const { return m_strength; }

int CCameraBehavior::IsScriptedBehavior() { return 0; }

// Not read by any code
extern "C" const char lbl_8026D600[] = "Blocking on an async load for CRC=%x.\n";
extern "C" const float lbl_8026D628 = 0.0f;
extern "C" const float lbl_8026D62C = 0.0f;

CCameraBehavior::CCameraBehavior(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
    Initialize();
}

void CCameraBehavior::Initialize() {
    m_maxStrength = 1.0f;
    m_timeToReachMaxStrength = 0.0f;
    m_timeToTurnOff = 0.0f;
    m_affectsTarget = 0;
    m_horizontalOffset = 0.0f;
    m_verticalOffset = 0.0f;
    m_preventsUserControl = 0;
    m_turnBackOnTime = 0.0f;
    m_hasCinematicPriority = 0;
    m_strength = 1.0f;
    m_isShown = 0;
    m_updateNumber = 0;
    m_startsCountdown = 0;
    m_collidesWhileActive = 0;
    m_weight = 1.0f;
    unknown668 = 0.0f;
    m_flags = 0;
}

void CCameraBehavior::Setup() {
    CActor::Setup();
    SetRendered(0);
    m_privateSettings |= 1;
}

// Message 1 sets the weight.
int CCameraBehavior::HandleMessage(CActor* from, int message, const void* first, const void* second) {
    if (message == 1)
        m_weight = *static_cast<const float*>(first);
    else
        CActor::HandleMessage(from, message, first, second);
    return 0;
}

int CCameraBehavior::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__15CCameraBehavior))
        found = 1;
    else if (CActor::ParseProperty(parser))
        found = 1;
    return found;
}

// Not read by any code
extern "C" const float lbl_8026D63C = 1.0f;
extern "C" const float lbl_8026D640 = 0.0f;

// Turns on
void CCameraBehavior::TurnOn() {
    Setup__20CCosineInterpolationFfff(&m_blend, 0.0f, m_maxStrength, m_timeToReachMaxStrength);
    RemovePublicSetting(PublicSettingType(0x4000));
    AddPublicSetting(PublicSettingType(0x80000));
    if (m_timeToReachMaxStrength == 0.0f)
        m_flags |= 8;
    m_flags &= ~6;
    ClearStandbyState();
    CActor::TurnOn();
}

// Turns off; the next update does the work.
void CCameraBehavior::TurnOff() {
    if (m_isOn) {
        m_flags |= 2;
        CActor::TurnOff();
    }
    ClearStandbyState();
}

// Not read by any code
extern "C" const float lbl_8026D648 = 0.0f;

// Is off, and does not turn on
int CCameraBehavior::IsInactive() const {
    if (Strength() <= 0.0f && m_blend.EndsAtZero() && m_blend.IsOver())
        return 1;
    return 0;
}

// Turns off now
int CCameraBehavior::IsTurningOff() const {
    if ((m_blend.EndsAtZero() && !m_blend.IsOver()) || (m_flags & 2))
        return 1;
    return 0;
}

// Turns on now
int CCameraBehavior::IsTurningOn() const {
    if (!m_blend.EndsAtZero() && !m_blend.IsOver())
        return 1;
    return 0;
}

CBlendedCamera* CCameraBehavior::Camera() const { return BlendedCamera(this); }

int CCameraBehavior::ShouldGenerateSuggestedPosition() {
    if (m_affectsTarget && m_horizontalOffset > 0.0f && m_verticalOffset > 0.0f) {
        CThirdPersonCamera* camera = GetThirdPersonCamera();
        if (camera)
            return HasFocusActor(camera);
    }
    return 0;
}

// Starts the countdown of TurnBackOnCountdown when Stop() asked for it.
void CCameraBehavior::HandleUserControlEnds() {
    if (m_startsCountdown) {
        m_startsCountdown = 0;
        if (m_turnBackOnTime != -1.0f)
            m_countdown = m_turnBackOnTime;
    }
}

// Counts down and turns on again.
void CCameraBehavior::UpdateStandbyState(float dt) {
    if (m_countdown > 0.0f) {
        m_countdown -= dt;
        if (m_countdown < 0.0f && !m_isOn)
            TurnOn();
    }
}

// Turns off, and on again after some time.
void CCameraBehavior::PutOnStandby() {
    if (m_isOn) {
        TurnOff();
        if (m_turnBackOnTime != -1.0f)
            m_startsCountdown = 1;
    }
}

void CCameraBehavior::ClearStandbyState() {
    m_startsCountdown = 0;
    m_countdown = -1.0f;
}

void CCameraBehavior::EnableNoCameraCollisionFaceFlags() {
    m_OldNonCollidingFlags__15CCameraBehavior = NonCollidingFaceFlags__15CollisionOctreev();
    SetNonCollidingFaceFlags__15CollisionOctreeUc(m_OldNonCollidingFlags__15CCameraBehavior | _g_Game->m_cameraSettings->m_noCollisionFaceFlags);
}

void CCameraBehavior::DisableNoCameraCollisionFaceFlags() { SetNonCollidingFaceFlags__15CollisionOctreeUc(m_OldNonCollidingFlags__15CCameraBehavior); }

// Name INFERRED (not recovered): describes what the code does.
void CCameraBehavior::End() { CActor::End(); }

// Not read by any code
extern "C" const char lbl_8026D66C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern "C" const char lbl_8026D698[] = "OS HALTED in DebugHalt()\n";
extern "C" const int lbl_8026D6B4 = 60;
extern "C" const float lbl_8026D6B8 = 1.0f / 60.0f;
