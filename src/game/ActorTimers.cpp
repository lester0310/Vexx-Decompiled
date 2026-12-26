// Vexx (GJXP51) - CActorTimers: when an actor holds, hides and calls its timers
// INFERRED: the file name, from the class.
// Range: 0x800FF850 - 0x800FF974 (292 bytes, 4 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__12CActorTimers[]; // Hold, Hide
}

extern "C" {
extern const char lbl_8026B774[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B7A0[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B7BC = 0.0f;
extern const CProperty m_MemberProperties__12CActorTimers[] = {
    {"Hold", 13, 4, 0},
    {"Hide", 13, 8, 0},
    {0, 0, 0, 0},
};
}

CActorTimers::CActorTimers() {
    m_hold = 0.0f;
    m_hide = 0.0f;
    m_time = 0.0f;
}

bool CActorTimers::IsEmpty() const {
    return m_hold == 0.0f && m_hide == 0.0f && m_time == 0.0f && m_timers.IsEmpty();
}

int CActorTimers::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__12CActorTimers); }

bool CActorTimers::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__12CActorTimers) != 0; }
