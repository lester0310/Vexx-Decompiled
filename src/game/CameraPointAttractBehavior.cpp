// Vexx (GJXP51) - CCameraPointAttractBehavior: a point that attracts the camera or its view
// INFERRED: the file name, from the class.
// Range: 0x80118D9C - 0x80119140 (932 bytes, 9 functions). Built with -mps-float.
//
// Owns .rodata 0x8026DAF0-0x8026DB00, so the name and the constants of Update() must stay literals.
#include "game/camera_math.hpp"

class CCameraPointAttractBehavior : public CCameraBehavior {
public:
    static dynamic_cast_info_type m_dynamic_cast_info;

    CCameraPointAttractBehavior(const char* name, const char* className, const char* geometryFileName);
    static CActor* Make(const char* name, const char* className, const char* geometryFileName);
    void Initialize();
    virtual const dynamic_cast_info_type* dynamic_cast_info() const;
    virtual void Update(float time);
    virtual void Setup();
    virtual void TurnOn();
    virtual ~CCameraPointAttractBehavior();
    virtual int IsScriptedBehavior();
};

void CCameraPointAttractBehavior::Update(float time) {
    CCameraBehavior::Update(time);
    if (Camera() && Weight() > 0.0f) {
        float rest = 1.0f - Weight();
        if (m_affectsTarget) {
            Camera()->AddLookAtPosition(m_position, Weight(), Priority(m_hasCinematicPriority ? 3 : 2), 1, "Point");
            Camera()->SetLookAtPriorityAttenuation(Priority(1), rest);
            if (m_hasCinematicPriority)
                Camera()->SetLookAtPriorityAttenuation(Priority(2), rest);
            if (ShouldGenerateSuggestedPosition()) {
                AddPositionToCamera(SuggestedPosition(), Priority(m_hasCinematicPriority ? 3 : 2), 1, "Point");
                Camera()->SetPriorityAttenuation(Priority(1), rest);
                if (m_hasCinematicPriority)
                    Camera()->SetPriorityAttenuation(Priority(2), rest);
            }
        } else {
            AddPositionToCamera(CopyOfPosition(this), Priority(m_hasCinematicPriority ? 4 : 3), 1, "Point");
            if (m_hasCinematicPriority)
                Camera()->SetPriorityAttenuation(Priority(3), rest);
            Camera()->SetPriorityAttenuation(Priority(2), rest);
            Camera()->SetPriorityAttenuation(Priority(1), rest);
        }
        if (!m_collidesWhileActive && !IsTurningOff())
            Camera()->m_flags |= 4;
    }
}

// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
CActor::dynamic_cast_info_type CCameraPointAttractBehavior::m_dynamic_cast_info __attribute__((aligned(8))) = {&CCameraBehavior::m_dynamic_cast_info};

const CActor::dynamic_cast_info_type* CCameraPointAttractBehavior::dynamic_cast_info() const { return &m_dynamic_cast_info; }

CCameraPointAttractBehavior::~CCameraPointAttractBehavior() {}

CActor* CCameraPointAttractBehavior::Make(const char* name, const char* className, const char* geometryFileName) {
    return new CCameraPointAttractBehavior(name, className, geometryFileName);
}

int CCameraPointAttractBehavior::IsScriptedBehavior() { return 1; }

CCameraPointAttractBehavior::CCameraPointAttractBehavior(const char* name, const char* className, const char* geometryFileName)
    : CCameraBehavior(name, className, geometryFileName) {
    Initialize();
}

void CCameraPointAttractBehavior::Initialize() { m_preventsUserControl = 1; }

void CCameraPointAttractBehavior::Setup() { CCameraBehavior::Setup(); }

void CCameraPointAttractBehavior::TurnOn() { CCameraBehavior::TurnOn(); }

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026DB00[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_8026DB28[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026DB54[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026DB70[] = "Filename not saved in release builds.";
}
