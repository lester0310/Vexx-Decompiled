// Vexx (GJXP51) - CPlayerLineMonitor: tells a listener how far the player is along a line
// INFERRED: the file name, from the class.
// Range: 0x801E4DC8 - 0x801E5550.
#include "game/creature_helper_types.hpp"

extern "C" {
void CDebugI_PrintToScreen_802269B0(CDebugI*, const char*, float, float, ...);
extern const void* const __vt__18CPlayerLineMonitor[];  // CPlayerLineMonitor
extern const char lbl_80286BE0[];
extern const char lbl_80286BB8[];
extern CDebugI lbl_80309C0C;
extern int lbl_8031ECE0;
extern const float lbl_80286BC8;
extern const float lbl_80286BCC;
extern const float lbl_80286BD0;
extern const float lbl_80286BD4;
extern const float lbl_80286BD8;
extern const float lbl_80286BDC;
extern const float lbl_80286C4C;
extern const float lbl_80286C50;
extern float lbl_80286C5C;
extern float lbl_80286C60;
extern const float lbl_80286C64;
}

// Projects the player onto the line and stops at both ends.
void CPlayerLineMonitor::ComputeScale() {
    CActor* player = Player__11CJinxedGameCFv(_g_JinxedGame);
    m_fraction = lbl_80286BC8;
    const vector3& position = player->m_position;

    vector3 a = position;
    a -= m_start;
    vector3 b = position;
    b -= m_end;
    vector3 axis = m_end;
    axis -= m_start;
    float projection = dot(axis, a);
    if (projection < lbl_80286BC8) {
        m_fraction = lbl_80286BC8;
        CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, m_fraction);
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
        if (projection < lbl_80286BC8) {
            m_fraction = lbl_80286BD4;
            CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, m_fraction);
            return;
        } else {
            float distance = x_sqrt__Ff(dot(a, a));
            NormalizeWith<lbl_80286BD8, lbl_80286BDC>(a);
            axis = m_end;
            axis -= m_start;
            float length = x_sqrt__Ff(dot(axis, axis));
            NormalizeWith<lbl_80286BD8, lbl_80286BDC>(axis);
            m_fraction = dot(a, axis) * distance / length;
        }
    }
    CDebugI_PrintToScreen_802269B0(&lbl_80309C0C, lbl_80286BB8, lbl_80286BCC, lbl_80286BD0, m_fraction);
}

extern "C" {
// 0x801E51F4
void fn_801E51F4(int initialize, int priority) {
    if (priority == 65535 && initialize)
        lbl_8031ECE0 = 0;
}

// 0x801E521C: the destructor of CPlayerLineMonitor
void fn_801E521C(CPlayerLineMonitor* self, int flags) {
    SetMethodTable(self, __vt__18CPlayerLineMonitor);
    __dt__6CActorFv(self, flags);
}

// 0x801E524C: Make
CPlayerLineMonitor* Make__18CPlayerLineMonitorFPCcPCcPCc(const char* name, const char* className, const char* geometryFileName) {
    return fn_801E5294(static_cast<CPlayerLineMonitor*>(operator new(648)), name, className, geometryFileName);
}

// 0x801E5294: the constructor
CPlayerLineMonitor* fn_801E5294(CPlayerLineMonitor* self, const char* name, const char* className, const char* geometryFileName) {
    __ct__6CActorFPCcPCcPCc_800BA2D4(self, name, className, geometryFileName);
    SetMethodTable(self, __vt__18CPlayerLineMonitor);
    self->fn_801E52D8();
    return self;
}
}

// 0x801E52D8
void CPlayerLineMonitor::fn_801E52D8() {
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

void CPlayerLineMonitor::TurnOn() {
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

void CPlayerLineMonitor::TurnOff() {
    m_listener = 0;
    m_fraction = lbl_80286C64;
    CActor::TurnOff();
    RemovePublicSetting(kAlwaysUpdates);
}

void CPlayerLineMonitor::HandleTriggeredLinkEvent(unsigned char event, CActor* other) {
    if (event == 79)
        m_listener = other;
}

void CPlayerLineMonitor::Update(float) {
    if (m_isOn) {
        ComputeScale();
        CActor* listener = m_listener;
        if (listener) {
            listener->HandleMessage(this, 1, &m_fraction, 0);
        } else {
            vector3 position = m_position;
            Print__7CDebugIFiPCce(&lbl_80309C00, 0, lbl_80286BE0, position.x, position.y, position.z);
        }
    }
}

extern "C" void fn_801E5524() {
    fn_801E51F4(1, 65535);
}
