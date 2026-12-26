// Vexx (GJXP51) - CCameraVectorBehavior: a camera at a fixed offset from what it looks at
// INFERRED: the file name, from the class.
// Range: 0x8011A498 - 0x8011A958 (1216 bytes, 10 functions). Built with -mps-float.
//
// Owns .rodata 0x8026DCB0-0x8026DD80, so the name and the constants of Update() must stay literals. After them retail has a
// string that no function here reads, so the later constants are external.
#include "game/camera_math.hpp"

// A property that a level file can set: its name, the kind of value, and where it is in the object
struct CProperty {
    const char* m_name;
    int m_kind;
    int m_offset;
    const float* m_scale;
};

class CCameraVectorBehavior : public CCameraBehavior {
public:
    vector3 CalculateCurrentPosition(float time) const;

    vector3 m_offset; // 720

    static dynamic_cast_info_type m_dynamic_cast_info;

    CCameraVectorBehavior(const char* name, const char* className, const char* geometryFileName);
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void Initialize();
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;
    virtual void Update(float time);
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void Setup();
    virtual ~CCameraVectorBehavior();
    virtual int IsScriptedBehavior();
};

extern "C" {
extern const CProperty MemberProperties__21CCameraVectorBehavior[] = {{0, 0, 0, 0}};  // no properties of its own
}

static inline void SetOffset(CCameraVectorBehavior* self, vector3 offset) { self->m_offset = offset; }
static inline vector3 Backward() { return vector3(0.0f, 0.0f, -1.0f); }

// The position of the focus actor, or else the point that the camera looks at, plus the offset.
vector3 CCameraVectorBehavior::CalculateCurrentPosition(float) const {
    vector3 position = m_position;
    if (Camera()) {
        CThirdPersonCamera* camera = GetThirdPersonCamera();
        if (camera) {
            if (camera->m_focusActor.Get())
                position = camera->m_focusActor.Get()->m_position;
            else
                position = camera->LookAtPosition();
        } else {
            position = Camera()->LookAtPosition();
        }
        position += m_offset;
    }
    return position;
}

void CCameraVectorBehavior::Update(float dt) {
    CCameraBehavior::Update(dt);
    if (Weight() > 0.0f) {
        float rest = 1.0f - Weight();
        SetPosition(CalculateCurrentPosition(dt));
        if (Camera()) {
            Camera()->AddPosition(Position(this), Weight(), Priority(2), 1, "Vector");
            Camera()->SetPriorityAttenuation(Priority(1), rest);
            if (!m_collidesWhileActive && !IsTurningOff())
                Camera()->m_flags |= 4;
        }
    }
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CCameraVectorBehavior::m_dynamic_cast_info __attribute__((aligned(8))) = {&CCameraBehavior::m_dynamic_cast_info};

const CActor::dynamic_cast_info_type* CCameraVectorBehavior::dynamic_cast_info() const { return &m_dynamic_cast_info; }

CCameraVectorBehavior::~CCameraVectorBehavior() {}

CActor* CCameraVectorBehavior::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CCameraVectorBehavior(name, className, geometryFileName);
}

int CCameraVectorBehavior::IsScriptedBehavior() { return 1; }

CCameraVectorBehavior::CCameraVectorBehavior(const char* name, const char* className, const char* geometryFileName) : CCameraBehavior(name, className, geometryFileName) {
    Initialize();
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026DCD0[] = "Blocking on an async load for CRC=%x.\n";
}

void CCameraVectorBehavior::Initialize() {
    m_offset.Set(0.0f, 0.0f, -5.0f);
    m_preventsUserControl = 1;
}

// No code of the game reads these
extern "C" {
extern const float lbl_8026DD00 = 0.0f;
extern const float lbl_8026DD04 = -1.0f;
}

void CCameraVectorBehavior::Setup() {
    CCameraBehavior::Setup();
    vector3 backward = Backward();
    SetOffset(this, WorldDirection(backward));
    if (!m_affectsTarget)
        m_flags |= 1;
}

int CCameraVectorBehavior::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (GetProperty__15CTextFileParserFPvPC9CProperty(&parser, this, MemberProperties__21CCameraVectorBehavior))
        found = 1;
    else if (CCameraBehavior::ParseProperty(parser))
        found = 1;
    return found;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026DD10[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026DD3C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026DD58[] = "Filename not saved in release builds.";
}
