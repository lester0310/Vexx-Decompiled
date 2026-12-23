// Vexx (GJXP51) - CActorTimers: when an actor holds, hides and calls its timers
// Range: 0x800FF850 - 0x800FF974 (292 bytes, 4 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty lbl_8026B7D0[]; // Hold, Hide
extern const float lbl_8026B800;       // 0.0
extern const float lbl_8026B804;       // 0.0
}

CActorTimers::CActorTimers() {
    m_hold = lbl_8026B800;
    m_hide = lbl_8026B800;
    m_time = lbl_8026B800;
}

bool CActorTimers::IsEmpty() const {
    return m_hold == lbl_8026B804 && m_hide == lbl_8026B804 && m_time == lbl_8026B804 && m_timers.IsEmpty();
}

int CActorTimers::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, lbl_8026B7D0); }

bool CActorTimers::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(lbl_8026B7D0) != 0; }
