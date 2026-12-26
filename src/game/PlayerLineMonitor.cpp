// Vexx (GJXP51) - CPlayerLineMonitor: tells a listener how far the player is along a line
// INFERRED: the file name, from the class.
// Range: 0x801E4DC8 - 0x801E5550. The class has its functions in the order of retail.
#include "game/creature_helper_types.hpp"

extern "C" {
void CDebugI_PrintToScreen_802269B0(CDebugI*, const char*, float, float, ...);
extern CDebugI lbl_80309C0C;

// The numbers of the late functions. Two more stand between them (0x80286C54), a trace of something that is not known, so the file cannot own them.
extern const float lbl_80286C4C;  // 0
extern const float lbl_80286C50;  // 1
extern float lbl_80286C5C;        // 0
extern float lbl_80286C60;        // 1
extern const float lbl_80286C64;  // 0
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80286B48[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286B74[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286B90[] = "Filename not saved in release builds.";
}

// Nothing reads it. INFERRED: the name and the type
static CEmptyOwner s_owner;

// The pragmas make this file the home of the inline functions of the class.
#pragma implementation
#pragma interface

class CPlayerLineMonitor : public CActor {
public:
    // Name INFERRED (not recovered): describes what the code does.
    virtual ~CPlayerLineMonitor() {}
    static CActor* Make(const char* name, const char* className, const char* geometryFileName) {
        return new CPlayerLineMonitor(name, className, geometryFileName);
    }
    CPlayerLineMonitor(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
        Init();
    }
    // INFERRED: the name
    void Init() {
        m_listener = 0;
        m_fraction = lbl_80286C4C;
        vector3& start = m_start;
        vector3& end = m_end;
        start.z = lbl_80286C4C;
        start.y = lbl_80286C4C;
        start.x = lbl_80286C4C;
        end.x = lbl_80286C4C;
        end.y = lbl_80286C4C;
        end.z = lbl_80286C50;
        SetCollides(0);
    }
    virtual void TurnOn();
    virtual void TurnOff();
    virtual void HandleTriggeredLinkEvent(unsigned char event, CActor* other);
    virtual void Update(float time);
    void ComputeScale();

    CActor* m_listener;  // 616
    float m_fraction;    // 620: 0 at the start, 1 at the end
    vector3 m_start;     // 624
    vector3 m_end;       // 636
};

// Projects the player onto the line and stops at both ends.
void CPlayerLineMonitor::ComputeScale() {
    CActor* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    m_fraction = 0.0f;
    const vector3& position = player->m_position;

    vector3 a = position;
    a -= m_start;
    vector3 b = position;
    b -= m_end;
    vector3 axis = m_end;
    axis -= m_start;
    float projection = dot(axis, a);
    if (projection < 0.0f) {
        m_fraction = 0.0f;
        CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, "Scale: %7.3f", 10.0f, 150.0f, m_fraction);
        return;
    } else {
        float nx = -axis.x;
        float ny = -axis.y;
        float nz = -axis.z;
        float bx = b.x;
        float by = b.y;
        float bz = b.z;
        axis.x = nx;
        axis.y = ny;
        axis.z = nz;
        projection = nx * bx + ny * by + nz * bz;
        if (projection < 0.0f) {
            m_fraction = 1.0f;
            CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, "Scale: %7.3f", 10.0f, 150.0f, m_fraction);
            return;
        } else {
            float distance = x_sqrt__Ff(dot(a, a));
            NormalizeRescaled(a);
            axis = m_end;
            axis -= m_start;
            float length = x_sqrt__Ff(dot(axis, axis));
            NormalizeRescaled(axis);
            m_fraction = dot(a, axis) * distance / length;
        }
    }
    CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, "Scale: %7.3f", 10.0f, 150.0f, m_fraction);
}

inline void CPlayerLineMonitor::TurnOn() {
    vector3& position = m_position;
    m_start = position;
    vector3 direction;
    const float* zero = &lbl_80286C5C;
    const float* forward = &lbl_80286C60;
    direction.x = *zero;
    direction.y = *zero;
    direction.z = *forward;
    vector3 world = WorldDirection(direction);
    vector3& end = m_end;
    Assign(end, world);
    end += position;
    CActor::TurnOn();
    AddPublicSetting(kAlwaysUpdates);
}

inline void CPlayerLineMonitor::TurnOff() {
    m_listener = 0;
    m_fraction = lbl_80286C64;
    CActor::TurnOff();
    RemovePublicSetting(kAlwaysUpdates);
}

inline void CPlayerLineMonitor::HandleTriggeredLinkEvent(unsigned char event, CActor* other) {
    if (event == 79) m_listener = other;
}

inline void CPlayerLineMonitor::Update(float) {
    if (m_isOn) {
        ComputeScale();
        CActor* listener = m_listener;
        if (listener) {
            listener->HandleMessage(this, 1, &m_fraction, 0);
        } else {
            vector3 position = m_position;
            Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Player Line Monitor at %3.2f,%3.2f,%3.2f has no attached object!\n", position.x, position.y,
                                  position.z);
        }
    }
}

extern "C" {
extern const char lbl_80286C24[] = "Blocking on an async load for CRC=%x.\n";
}
