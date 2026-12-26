// Vexx (GJXP51) - CActorShadow: size and strength of the shadow of an actor
// INFERRED: the file name, from the class.
// Range: 0x800FEBC0 - 0x800FECCC (268 bytes, 5 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__12CActorShadow[]; // a_shl, a_shw, a_shh, a_shs
extern const float lbl_8026B714;       // 0.0
extern const float lbl_8026B718;       // 0.0
extern const float lbl_8026B71C;       // 0.0
}

CActorShadow::CActorShadow() : m_length(lbl_8026B714), m_width(lbl_8026B714), m_height(lbl_8026B714) {
    m_strength = lbl_8026B714;
}

bool CActorShadow::IsEmpty() const { return m_length == lbl_8026B718; }

CActorShadow::~CActorShadow() {}

int CActorShadow::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties__12CActorShadow)) {
        found = 1;
        if (m_width <= lbl_8026B71C)
            m_width = m_length;
    }
    return found;
}

bool CActorShadow::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__12CActorShadow) != 0; }
