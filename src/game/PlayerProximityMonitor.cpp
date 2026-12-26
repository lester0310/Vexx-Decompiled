// Vexx (GJXP51) - CPlayerProximityMonitor: tells a listener how near the player is
// INFERRED: the file name, from the class.
// Range: 0x801E5550 - 0x801E5B20.
#include "game/creature_helper_types.hpp"

extern "C" {
void LogWarning__5CGameFPCce(CGame*, const char*, ...);
extern const void* const __vt__23CPlayerProximityMonitor[];  // CPlayerProximityMonitor
extern const CProperty MemberProperties__23CPlayerProximityMonitor[];
extern const char lbl_80286CE8[];
extern const char lbl_80286D28[];
extern int lbl_8031ECE8;
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80286C68[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80286C94[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80286CB0[] = "Filename not saved in release builds.";
extern const float lbl_80286CD8 = 0.0f;
}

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

extern "C" {
extern const char lbl_80286CE8[] = "Attenuation Pt. at %3.2f,%3.2f,%3.2f has no attached object!\n";
extern const char lbl_80286D28[] = "Possible Error:Player Proximity Montior at %3.2f, %3.2f, %3.2f has non-uniform scaling.\n";
}

void CPlayerProximityMonitor::TurnOn() {
    CActor::TurnOn();
    vector3& scale = m_scale;
    if (scale.x != scale.y || scale.x != scale.z) {
        vector3 position = m_position;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286D28, position.x, position.y, position.z);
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

extern "C" {
// 0x801E5810
void fn_801E5810(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECE8 = 0;
}

// 0x801E5838: Make
CPlayerProximityMonitor* Make__23CPlayerProximityMonitorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    return __ct__23CPlayerProximityMonitorFPCcPCcPCc(static_cast<CPlayerProximityMonitor*>(operator new(640)), name, className, geometryFileName);
}

CPlayerProximityMonitor* __ct__23CPlayerProximityMonitorFPCcPCcPCc(CPlayerProximityMonitor* self, const char* name, const char* className, const char* geometryFileName) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__23CPlayerProximityMonitor);
    self->Init();
    return self;
}

void __dt__23CPlayerProximityMonitorFv(CPlayerProximityMonitor* self, int flags) {
    SetMethodTable(self, __vt__23CPlayerProximityMonitor);
    __dt__6CActorFv(self, flags);
}
}

extern "C" {
extern const CProperty MemberProperties__23CPlayerProximityMonitor[] = {
    {"MinRadius", 13, 620, 0},
    {"IgnoreHeightDelta", 8, 628, 0},
    {"Invert", 8, 632, 0},
    {0, 0, 0, 0},
};
extern const char lbl_80286F18[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_80286F40 = 0.5f;
}

void CPlayerProximityMonitor::Init() {
    m_ignoresHeight = 0;
    m_isInverted = 0;
    m_minimumRadius = 0.0f;
    m_nearness = 0.0f;
    SetRendered(0);
    SetCollides(0);
    m_listener = 0;
    TurnOff();
}

void CPlayerProximityMonitor::Update(float time) {
    if (m_isOn) {
        ComputeScale();
        CActor* listener = m_listener;
        if (listener) {
            listener->HandleMessage(this, 1, &m_nearness, 0);
        } else {
            vector3 position = m_position;
            LogWarning__5CGameFPCce(_g_JinxedGame, lbl_80286CE8, position.x, position.y, position.z);
        }
        CActor::Update(time);
    }
}

void CPlayerProximityMonitor::TurnOff() {
    m_listener = 0;
    CActor::TurnOff();
    RemovePublicSetting(kAlwaysUpdates);
}

void CPlayerProximityMonitor::HandleTriggeredLinkEvent(unsigned char event, CActor* other) {
    if (event == 79)
        m_listener = other;
}

float CPlayerProximityMonitor::Strength() const {
    return m_nearness;
}

int CPlayerProximityMonitor::ParseProperty(CTextFileParser& parser) { return ParseOwnOrActorProperty(this, parser, MemberProperties__23CPlayerProximityMonitor); }

extern "C" {
// 0x801E5AF4
void fn_801E5AF4() {
    fn_801E5810(1, 65535);
}
}
