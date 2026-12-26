// Vexx (GJXP51) - CActorShadow: size and strength of the shadow of an actor
// INFERRED: the file name, from the class.
// Range: 0x800FEBC0 - 0x800FECCC (268 bytes, 5 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__12CActorShadow[]; // a_shl, a_shw, a_shh, a_shs
}

extern "C" {
extern const char lbl_8026B658[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B684[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B6A0 = 0.0f;
extern const CProperty m_MemberProperties__12CActorShadow[] = {
    {"a_shl", 13, 4, 0},
    {"a_shw", 13, 8, 0},
    {"a_shh", 13, 16, 0},
    {"a_shs", 13, 12, 0},
    {0, 0, 0, 0},
};
}

CActorShadow::CActorShadow() : m_length(0.0f), m_width(0.0f), m_height(0.0f) {
    m_strength = 0.0f;
}

bool CActorShadow::IsEmpty() const { return m_length == 0.0f; }

CActorShadow::~CActorShadow() {}

int CActorShadow::ParseProperty(CTextFileParser& parser) {
    int found = 0;
    if (parser.GetProperty(this, m_MemberProperties__12CActorShadow)) {
        found = 1;
        if (m_width <= 0.0f)
            m_width = m_length;
    }
    return found;
}

bool CActorShadow::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__12CActorShadow) != 0; }
