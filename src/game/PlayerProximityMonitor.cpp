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
extern const char lbl_80286D84[];
extern const char lbl_80286DDC[];
extern const char lbl_80286E38[];
extern const char lbl_80286E70[];
extern const float lbl_80286EAC;
extern int lbl_8031ECE8;
extern const float lbl_80286CDC;
extern const float lbl_80286CE0;
extern const float lbl_80286CE4;
extern const float lbl_80286F44;
extern const float lbl_80286EA8;
}

// Can ignore the height or turn the result around.
void CPlayerProximityMonitor::ComputeScale() {
    CActor* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    m_nearness = lbl_80286CDC;
    if (player) {
        vector3 way = m_position;
        way -= player->m_position;
        if (m_ignoresHeight)
            way.y = lbl_80286CDC;
        float square = dot(way, way);
        float radius = m_scale.x * lbl_80286CE0;
        if (square <= radius * radius) {
            float distance = x_sqrt__Ff(square);
            float inner = m_minimumRadius;
            distance = (distance - inner) / (m_scale.x * lbl_80286CE0 - inner);
            inner = lbl_80286CE4 - distance;
            m_nearness = inner;
            m_nearness = m_nearness > lbl_80286CE4 ? lbl_80286CE4 : m_nearness;
        }
        if (m_isInverted)
            m_nearness = lbl_80286CE4 - m_nearness;
    }
}

void CPlayerProximityMonitor::TurnOn() {
    CActor::TurnOn();
    vector3& scale = m_scale;
    if (scale.x != scale.y || scale.x != scale.z) {
        vector3 position = m_position;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286D28, position.x, position.y, position.z);
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286D84, m_scale.x * lbl_80286EA8);
    }
    if (m_minimumRadius > m_scale.x * lbl_80286EA8) {
        vector3 position = m_position;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286DDC, position.x, position.y, position.z);
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286E38, m_scale.x * lbl_80286EA8);
        m_minimumRadius = lbl_80286EAC;
        Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286E70);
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

void CPlayerProximityMonitor::Init() {
    m_ignoresHeight = 0;
    m_isInverted = 0;
    m_minimumRadius = lbl_80286F44;
    m_nearness = lbl_80286F44;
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
