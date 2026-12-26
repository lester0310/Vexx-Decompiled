// Vexx (GJXP51) - CCameraCircleBehavior: a camera on a circle around a point
// INFERRED: the file name, from the class.
// Range: 0x801175EC - 0x8011852C (3904 bytes, 17 functions). Built with -mps-float.
//
// Owns .rodata 0x8026D7D0-0x8026D9F0. Its constants must stay literals: the compiler writes them in the order of the functions.
#include "game/camera_math.hpp"
// A property that a level file can set: its name, the kind of value, and where it is in the object
struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};
// Texts of the shared headers. No code of the game reads these.
extern "C" {
extern const char lbl_8026D7D0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026D7FC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026D818[] = "Filename not saved in release builds.";
extern const float lbl_8026D840 = 0.0f;
}
extern "C" {
extern const CProperty MemberProperties__21CCameraCircleBehavior[];        // properties
}

extern "C" {
float x_ModAngle__Ff(float);
float x_ModAngle2__Ff(float);
void x_sincos__FfRfRf(float angle, float& sine, float& cosine);
float FloatCosBlend__Fffff(float from, float to, float time, float duration);
}

inline float Absolute(float value) { return value < 0.0f ? -value : value; }
inline float WithSign(float size, float sign) {
    if (sign < 0.0f)
        size = -size;
    return size;
}
inline float Min(float a, float b) { return a <= b ? a : b; }
inline float Max(float a, float b) { return a >= b ? a : b; }

// The same as SetLength, in the form that this file has
inline vector3& SetLengthOf(vector3& v, float length) {
    float scale = v.Length();
    if (scale > 0.0f)
        scale = length / scale;
    else
        scale = 0.0f;
    return v *= scale;
}

class CCameraCircleBehavior : public CCameraBehavior {
public:
    float Radius() const;
    float YawFromPosition(const vector3& point) const;
    vector3 PositionBasedOnYaw(float yaw) const;
    void CalculateCurrentlyDesiredPosition();
    float MinYawOffset() const;
    float CurrentlyDesiredYaw() const;
    vector3 CalculateCurrentPosition(float time);

    int m_isYLocked;                  // 720
    float m_playerVerticalDifference; // 724
    float m_maxYawDifference;         // 728
    float m_additionalRadius;         // 732
    float m_minimumRadius;            // 736
    vector3 m_start;                  // 740
    vector3 m_current;                // 752

    static dynamic_cast_info_type m_dynamic_cast_info;

    CCameraCircleBehavior(const char* name, const char* className, const char* geometryFileName);
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void Initialize();
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual ~CCameraCircleBehavior();
    virtual int IsScriptedBehavior();
    virtual void TurnOn();
};

// The angle at which a point is, seen from the middle of the circle
static inline float YawOf(const CCameraCircleBehavior* self, const vector3& point) {
    vector3 offset = point;
    offset -= Position(self);
    offset.z = -offset.z;
    return -Heading(offset);
}

void CCameraCircleBehavior::TurnOn() {
    CCameraBehavior::TurnOn();
    CalculateCurrentlyDesiredPosition();
    if (Camera()) {
        m_current = PositionBasedOnYaw(YawFromPosition(Camera()->m_position));
    } else {
        m_current = ForwardInWorld();
        SetLengthOf(m_current, Radius());
        m_current += Position(this);
    }
}

void CCameraCircleBehavior::CalculateCurrentlyDesiredPosition() {
    CThirdPersonCamera* camera = ActorCast<CThirdPersonCamera, &CThirdPersonCamera::m_dynamic_cast_info>(Camera());
    if (camera) {
        vector3 focus = camera->m_focusActor.Get()->m_position;
        m_start = PositionBasedOnYaw(YawFromPosition(focus));
    } else {
        m_start = m_position;
    }
}

vector3 CCameraCircleBehavior::PositionBasedOnYaw(float yaw) const {
    yaw = x_ModAngle__Ff(yaw);
    vector3 position(0.0f, 0.0f, -Radius());
    float sine, cosine;
    x_sincos__FfRfRf(yaw, sine, cosine);
    RotateY(position, sine, cosine);
    position += Position(this);
    if (!m_isYLocked) {
        CThirdPersonCamera* camera = ActorCast<CThirdPersonCamera, &CThirdPersonCamera::m_dynamic_cast_info>(Camera());
        if (camera->m_focusActor.Get())
            position.y = camera->m_focusActor.Get()->m_position.y + m_playerVerticalDifference;
        else
            position.y = camera->LookAtPosition().y + m_playerVerticalDifference;
    }
    return position;
}

extern "C" {
extern const char lbl_8026D84C[] = "PlayerVerticalDifference";
extern const char lbl_8026D868[] = "CameraYLocked";
extern const char lbl_8026D878[] = "MaxYawDifference";
extern const char lbl_8026D88C[] = "AdditionalRadius";
extern const char lbl_8026D8A0[] = "MinimumRadius";
extern const CProperty MemberProperties__21CCameraCircleBehavior[] = {
    {lbl_8026D84C, 13, 724, 0},
    {lbl_8026D868, 8, 720, 0},
    {lbl_8026D878, 13, 728, 0},
    {lbl_8026D88C, 13, 732, 0},
    {lbl_8026D8A0, 13, 736, 0},
    {0, 0, 0, 0},
};
}

float CCameraCircleBehavior::MinYawOffset() const {
    float result = 0.0f;
    if (!m_affectsTarget) {
        vector3 offset = Camera()->LookAtPosition();
        offset -= Position(this);
        offset.y = 0.0f;
        float part = Radius();
        float distance = Absolute(part - offset.Length());
        float most = 5.0f;
        float additional = m_additionalRadius;
        if (most <= additional)
            part = most;
        else
            part = additional;
        if (distance < part) {
            part = distance / part;
            float rest = Min(1.0f, 1.0f - part);
            part = result >= rest ? result : rest; // result is still 0
            part *= part;
            result = Min(0.523598776f, m_maxYawDifference) * part;
        }
    }
    return result;
}

float CCameraCircleBehavior::CurrentlyDesiredYaw() const {
    float difference = 0.0f;
    vector3 target = Camera()->LookAtPosition();
    CThirdPersonCamera* camera = GetThirdPersonCamera();
    if (camera && camera->m_focusActor.Get())
        target = camera->FocusActorPosition();
    float targetYaw = YawOf(this, target);
    float yaw = YawOf(this, m_current);
    float least = MinYawOffset();
    float most = m_maxYawDifference * 0.0174532924f;
    difference = x_ModAngle2__Ff(targetYaw - yaw);
    if (Absolute(difference) > most) {
        yaw = targetYaw;
        if (difference > 0.0f)
            yaw -= most;
        else
            yaw += most;
    } else if (Absolute(difference) < least) {
        yaw = targetYaw;
        if (difference < 0.0f)
            yaw += least;
        else
            yaw -= least;
    }
    return yaw;
}

vector3 CCameraCircleBehavior::CalculateCurrentPosition(float dt) {
    CThirdPersonCamera* camera = GetThirdPersonCamera();
    if (camera && camera->m_focusActor.Get()) {
        float target = CurrentlyDesiredYaw();
        float yaw = x_ModAngle2__Ff(YawOf(this, m_current));
        target = x_ModAngle2__Ff(target);
        float difference = x_ModAngle2__Ff(target - yaw);
        float speed = 1.57079633f;
        if (Absolute(difference) < 0.261799388f)
            speed = FloatCosBlend__Fffff(0.0f, 1.0f, Absolute(difference), 0.261799388f) * speed;
        float step = speed * dt;
        float next;
        if (m_hasCinematicPriority) {
            next = target;
            Camera()->m_flags |= 8;
        } else if (Absolute(difference) < step) {
            next = target;
        } else {
            next = yaw + WithSign(step, difference);
        }
        m_current = PositionBasedOnYaw(next);
    }
    return m_current;
}

void CCameraCircleBehavior::Update(float dt) {
    CCameraBehavior::Update(dt);
    if (Weight() > 0.0f) {
        float rest = 1.0f - Weight();
        CalculateCurrentPosition(dt);
        if (Camera()) {
            if (m_affectsTarget) {
                Camera()->AddLookAtPosition(m_current, Weight(), Priority(2), 1, "Circle");
                Camera()->SetLookAtPriorityAttenuation(Priority(1), rest);
                if (ShouldGenerateSuggestedPosition()) {
                    Camera()->AddPosition(SuggestedPosition(), Weight(), Priority(2), 1, "Circle");
                    Camera()->SetPriorityAttenuation(Priority(1), rest);
                }
            } else {
                AddPositionToCamera(m_current, Priority(m_hasCinematicPriority ? 4 : 3), 1, "Circle");
                if (m_hasCinematicPriority)
                    Camera()->SetPriorityAttenuation(Priority(3), rest);
                Camera()->SetPriorityAttenuation(Priority(2), rest);
                Camera()->SetPriorityAttenuation(Priority(1), rest);
            }
            if (!m_collidesWhileActive && !IsTurningOff())
                Camera()->m_flags |= 4;
        }
    }
}

float CCameraCircleBehavior::Radius() const {
    float radius = m_scale.x * 0.5f;
    if (m_additionalRadius > 0.0f) {
        if (Camera()) {
            vector3 offset;
            offset = Camera()->LookAtPosition();
            offset -= Position(this);
            radius = offset.Length() + m_additionalRadius;
        }
        radius = Max(radius, m_minimumRadius);
    }
    return radius;
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CCameraCircleBehavior::m_dynamic_cast_info __attribute__((aligned(8))) = {&CCameraBehavior::m_dynamic_cast_info};

const CActor::dynamic_cast_info_type* CCameraCircleBehavior::dynamic_cast_info() const { return &m_dynamic_cast_info; }

CCameraCircleBehavior::~CCameraCircleBehavior() {}

CActor* CCameraCircleBehavior::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CCameraCircleBehavior(name, className, geometryFileName);
}

int CCameraCircleBehavior::IsScriptedBehavior() { return 1; }

CCameraCircleBehavior::CCameraCircleBehavior(const char* name, const char* className, const char* geometryFileName) : CCameraBehavior(name, className, geometryFileName) {
    Initialize();
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026D950[] = "Blocking on an async load for CRC=%x.\n";
}

void CCameraCircleBehavior::Initialize() {
    m_isYLocked = 0;
    m_playerVerticalDifference = 0.0f;
    m_maxYawDifference = 0.0f;
    m_preventsUserControl = 1;
    SetAll(m_current, 0.0f);
    m_additionalRadius = 0.0f;
    m_minimumRadius = 0.0f;
}

void CCameraCircleBehavior::Setup() {
    CCameraBehavior::Setup();
    if (!m_affectsTarget)
        m_flags |= 1;
    m_updateOrder = 126;
}

float CCameraCircleBehavior::YawFromPosition(const vector3& point) const {
    vector3 offset = point;
    offset -= Position(this);
    offset.z = -offset.z;
    return -Heading(offset);
}

int CCameraCircleBehavior::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__21CCameraCircleBehavior))
        found = 1;
    else if (CCameraBehavior::ParseProperty(parser))
        found = 1;
    return found;
}

// No code of the game reads these
extern "C" {
extern const char lbl_8026D97C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026D9A8[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026D9C4 = 0.0f;
extern const char lbl_8026D9C8[] = "Filename not saved in release builds.";
}
