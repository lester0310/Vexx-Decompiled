// Vexx (GJXP51) - CPlayerProximityMonitor: tells a listener how near the player is
// INFERRED: the file name, from the class.
// Range: 0x801E5550 - 0x801E5B20. The class has its functions in the order of retail.
#include "game/creature_helper_types.hpp"

extern "C" void LogWarning__5CGameFPCce(CGame*, const char*, ...);

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80286C68[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286C94[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286CB0[] = "Filename not saved in release builds.";
extern const float lbl_80286CD8 = 0.0f;
}

// Nothing reads it. INFERRED: the name and the type
static CEmptyOwner s_owner;

// The pragmas make this file the home of the inline functions of the class.
#pragma implementation
#pragma interface

class CPlayerProximityMonitor : public CActor {
public:
    static CActor* Make(const char* name, const char* className, const char* geometryFileName) {
        return new CPlayerProximityMonitor(name, className, geometryFileName);
    }
    CPlayerProximityMonitor(const char* name, const char* className, const char* geometryFileName) : CActor(name, className, geometryFileName) {
        Init();
    }
    virtual ~CPlayerProximityMonitor() {}
    void Init() {
        m_ignoresHeight = 0;
        m_isInverted = 0;
        m_minimumRadius = 0.0f;
        m_nearness = 0.0f;
        SetRendered(0);
        SetCollides(0);
        m_listener = 0;
        TurnOff();
    }
    virtual void Update(float time);
    virtual void TurnOff();
    virtual void HandleTriggeredLinkEvent(unsigned char event, CActor* other);
    virtual float Strength() const;
    virtual int ParseProperty(CTextFileParser& parser);
    virtual void TurnOn();
    void ComputeScale();

    static const CProperty MemberProperties[];

    CActor* m_listener;     // 616
    float m_minimumRadius;  // 620: property "MinRadius"
    float m_nearness;       // 624: 1 inside the minimum radius, 0 outside the scale
    int m_ignoresHeight;    // 628: property "IgnoreHeightDelta"
    int m_isInverted;       // 632: property "Invert"
};

// Can ignore the height or turn the result around.
void CPlayerProximityMonitor::ComputeScale() {
    CActor* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    m_nearness = 0.0f;
    if (player) {
        vector3 way = m_position;
        way -= player->m_position;
        if (m_ignoresHeight)
            way.y = 0.0f;
        float square = dot(way, way);
        float radius = m_scale.x * 0.5f;
        if (square <= radius * radius) {
            float distance = x_sqrt__Ff(square);
            float inner = m_minimumRadius;
            distance = (distance - inner) / (m_scale.x * 0.5f - inner);
            inner = 1.0f - distance;
            m_nearness = inner;
            m_nearness = m_nearness > 1.0f ? 1.0f : m_nearness;
        }
        if (m_isInverted)
            m_nearness = 1.0f - m_nearness;
    }
}

inline void CPlayerProximityMonitor::Update(float time) {
    if (m_isOn) {
        ComputeScale();
        CActor* listener = m_listener;
        if (listener) {
            listener->HandleMessage(this, 1, &m_nearness, 0);
        } else {
            vector3 position = m_position;
            LogWarning__5CGameFPCce(_g_JinxedGame, "Attenuation Pt. at %3.2f,%3.2f,%3.2f has no attached object!\n", position.x, position.y,
                                    position.z);
        }
        CActor::Update(time);
    }
}

inline void CPlayerProximityMonitor::TurnOff() {
    m_listener = 0;
    CActor::TurnOff();
    RemovePublicSetting(kAlwaysUpdates);
}

inline void CPlayerProximityMonitor::HandleTriggeredLinkEvent(unsigned char event, CActor* other) {
    if (event == 79) m_listener = other;
}

inline float CPlayerProximityMonitor::Strength() const { return m_nearness; }

inline int CPlayerProximityMonitor::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, MemberProperties); }

void CPlayerProximityMonitor::TurnOn() {
    CActor::TurnOn();
    vector3& scale = m_scale;
    if (scale.x != scale.y || scale.x != scale.z) {
        vector3 position = m_position;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Possible Error:Player Proximity Montior at %3.2f, %3.2f, %3.2f has non-uniform scaling.\n", position.x, position.y, position.z);
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "X Scale of %3.2f will be used as the radius, but this may not be what was intended.\n", m_scale.x * 0.5f);
    }
    if (m_minimumRadius > m_scale.x * 0.5f) {
        vector3 position = m_position;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "Error:Player Proximity Montior at %3.2f, %3.2f, %3.2f has Minimum Radius set too large!\n", position.x, position.y, position.z);
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "The maximum allowed radius for this monitor is %3.2f\n", m_scale.x * 0.5f);
        m_minimumRadius = 0.0f;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, "This monitor's Minimum Radius has been set to zero.\n");
    }
    AddPublicSetting(kAlwaysUpdates);
}

const CProperty CPlayerProximityMonitor::MemberProperties[] = {
    {"MinRadius", 13, 620, 0},
    {"IgnoreHeightDelta", 8, 628, 0},
    {"Invert", 8, 632, 0},
    {0, 0, 0, 0},
};

extern "C" {
extern const char lbl_80286F18[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80286F40 = 0.5f;  // not read by any code
}
