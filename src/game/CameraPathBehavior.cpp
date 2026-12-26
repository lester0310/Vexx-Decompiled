// Vexx (GJXP51) - CCameraPathBehavior: a camera on a path
// INFERRED: the file name, from the class.
// Range: 0x8011852C - 0x80118D9C (2160 bytes, 13 functions). Built with -mps-float.
//
// Owns .rodata 0x8026D9F0-0x8026DAF0, so the constants of those functions must stay literals.
#include "game/camera_math.hpp"
#include "game/path_followers.hpp"
// A property that a level file can set: its name, the kind of value, and where it is in the object
struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};
extern "C" {
extern const char lbl_8026D9F0[] = "Behavior";
extern const CProperty MemberProperties__19CCameraPathBehavior[] = {
    {lbl_8026D9F0, 14, 720, 0},
    {0, 0, 0, 0},
};
}

struct FollowSpeed {
    int word0;
    float m_nearest;  // 4
    float m_near;     // 8
    float m_far;      // 12
};

extern "C" {
extern FollowSpeed FreeFollowCamBehParameters;
extern char Bruce[];              // CDebugI
void PrintToScreen(void* debug, const char* format, float x, float y, ...) __asm__("fn_print_to_screen");
}

enum { BEHAVIOR_PATH, BEHAVIOR_MOVE, BEHAVIOR_FOLLOW_ACTOR };

class CCameraPathBehavior : public CCameraBehavior {
public:
    int m_behavior;             // 720
    CBasePath* m_path;          // 724
    float m_time;               // 728

    static dynamic_cast_info_type m_dynamic_cast_info;

    CCameraPathBehavior(const char* name, const char* className, const char* geometryFileName);
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void Initialize();
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual ~CCameraPathBehavior();
    virtual int IsScriptedBehavior();
    void UpdateFOLLOW_ACTOR(float time);
    virtual int HandleMessage(CActor* from, int message, const void* first, const void* second);
    virtual void TurnOn();
    virtual void TurnOff();
};

// Four spellings of one accessor; the compiled code tells them apart.
static inline CPathFollower* Follower(const CActorSpecialties* specialties) { return static_cast<CPathFollower*>(specialties->m_pathFollower); }
static inline bool HasNoSpecialties(const CActor* actor) { return actor->m_specialties.IsNull(); }
static inline CPathFollower* PathFollower(const CActor* actor) { return actor->m_specialties.Get() ? static_cast<CPathFollower*>(actor->m_specialties->m_pathFollower) : 0; }
static inline CPathFollower* NestedPathFollower(const CActor* actor) { return actor->m_specialties.Get() ? Follower(actor->m_specialties.Get()) : 0; }
static inline CPathFollower* CheckedPathFollower(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : static_cast<CPathFollower*>(actor->m_specialties->m_pathFollower); }
static inline CPathFollower* NestedCheckedPathFollower(const CActor* actor) { return HasNoSpecialties(actor) ? 0 : Follower(actor->m_specialties.Get()); }

void CCameraPathBehavior::Setup() {
    CCameraBehavior::Setup();
    if (CheckedPathFollower(this)) {
        m_path = CheckedPathFollower(this)->m_path;
        if (m_behavior == BEHAVIOR_PATH) {
            m_path->Unitize();
            SetPathFollower(0);
        }
    }
    if (CheckedPathFollower(this))
        CheckedPathFollower(this)->Stop();
}

// Moves towards the focus of the camera: away from it when near, faster when far.
void CCameraPathBehavior::UpdateFOLLOW_ACTOR(float) {
    vector3 velocity = Camera()->LookAtPosition();
    velocity -= Position(this);
    velocity.y = 0.0f;
    float speed = 0.0f;
    float distance = velocity.Length();
    const float backwards = -7.5f;
    const float fastest = 10.0f;
    if (distance < FreeFollowCamBehParameters.m_nearest)
        speed = backwards;
    else if (distance < FreeFollowCamBehParameters.m_near)
        ; // near enough: stay
    else if (distance < FreeFollowCamBehParameters.m_far)
        speed = (distance - FreeFollowCamBehParameters.m_near) / (FreeFollowCamBehParameters.m_far - FreeFollowCamBehParameters.m_near) * fastest;
    else
        speed = fastest;
    SetLength(velocity, speed);
    PrintToScreen(Bruce, "Vel:%6.3f", 10.0f, 300.0f, speed);
    if (!m_physics)
        AddPhysics();
    m_physics->m_velocity = velocity;
}

void CCameraPathBehavior::Update(float dt) {
    CCameraBehavior::Update(dt);
    if (Weight() > 0.0f) {
        if (m_path) {
            switch (m_behavior) {
            case BEHAVIOR_PATH: {
                vector3 position;
                m_path->GetNextPosition(m_time, &position, 0, 0);
                SetPosition(position);
                break;
            }
            case BEHAVIOR_MOVE:
                if (PathFollower(this)->m_isAtEnd)
                    TurnOff();
                break;
            case BEHAVIOR_FOLLOW_ACTOR:
                UpdateFOLLOW_ACTOR(dt);
                break;
            }
        }
        float rest = 1.0f - Weight();
        if (Camera()) {
            if (m_affectsTarget) {
                Camera()->AddLookAtPosition(Position(this), Weight(), Priority(m_hasCinematicPriority ? 3 : 2), 1, "Path");
                Camera()->SetLookAtPriorityAttenuation(Priority(1), rest);
                if (m_hasCinematicPriority)
                    Camera()->SetLookAtPriorityAttenuation(Priority(2), rest);
                if (ShouldGenerateSuggestedPosition()) {
                    AddPositionToCamera(SuggestedPosition(), Priority(m_hasCinematicPriority ? 3 : 2), 1, "Path");
                    Camera()->SetPriorityAttenuation(Priority(1), rest);
                    if (m_hasCinematicPriority)
                        Camera()->SetPriorityAttenuation(Priority(2), rest);
                }
            } else {
                AddPositionToCamera(Position(this), Priority(m_hasCinematicPriority ? 4 : 3), 1, "Path");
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

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CCameraPathBehavior::m_dynamic_cast_info __attribute__((aligned(8))) = {&CCameraBehavior::m_dynamic_cast_info};

const CActor::dynamic_cast_info_type* CCameraPathBehavior::dynamic_cast_info() const { return &m_dynamic_cast_info; }

CCameraPathBehavior::~CCameraPathBehavior() {}

CActor* CCameraPathBehavior::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CCameraPathBehavior(name, className, geometryFileName);
}

int CCameraPathBehavior::IsScriptedBehavior() { return 1; }

CCameraPathBehavior::CCameraPathBehavior(const char* name, const char* className, const char* geometryFileName) : CCameraBehavior(name, className, geometryFileName) {
    Initialize();
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026DA48[] = "Blocking on an async load for CRC=%x.\n";
}

void CCameraPathBehavior::Initialize() {
    m_time = 0.0f;
    m_path = 0;
    m_behavior = 0;
    m_preventsUserControl = 1;
}

int CCameraPathBehavior::HandleMessage(CActor* from, int message, const void* first, const void* second) {
    if (message == 1)
        m_time = *static_cast<const float*>(first);
    else
        CCameraBehavior::HandleMessage(from, message, first, second);
    return 0;
}

int CCameraPathBehavior::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__19CCameraPathBehavior))
        found = 1;
    else if (CCameraBehavior::ParseProperty(parser))
        found = 1;
    return found;
}

void CCameraPathBehavior::TurnOn() {
    CCameraBehavior::TurnOn();
    if (m_behavior == BEHAVIOR_MOVE)
        NestedPathFollower(this)->Resume();
    if (m_path && m_behavior == BEHAVIOR_MOVE)
        NestedPathFollower(this)->Reset();
}

void CCameraPathBehavior::TurnOff() {
    if (CheckedPathFollower(this))
        NestedCheckedPathFollower(this)->Stop();
    CCameraBehavior::TurnOff();
}

// No code of the game reads these
extern "C" {
extern const float lbl_8026DA74 = -7.5f;
extern const float lbl_8026DA78 = 10.0f;
extern const float lbl_8026DA7C = 0.0f;
extern const char lbl_8026DA80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026DAAC[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026DAC8[] = "Filename not saved in release builds.";
}
