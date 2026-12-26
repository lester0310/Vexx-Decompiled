// Vexx (GJXP51) - CActorDrawInfo: transparency, render flags and changed materials of an actor
// INFERRED: the file name, from the class.
// Range: 0x800FE158 - 0x800FE340 (488 bytes, 8 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__14CActorDrawInfo[]; // a_alp, a_rnf
extern const float lbl_8026B32C;       // 1.0
extern const float lbl_8026B334;       // 1.0
}

CActorDrawInfo::CActorDrawInfo() { Initialize(); }

void CActorDrawInfo::Initialize() {
    m_look.m_alpha = lbl_8026B32C;
    m_look.m_renderFlags = 0;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CActorDrawInfo& CActorDrawInfo::operator=(const CActorDrawInfo& other) {
    m_look = other.m_look;
    return *this;
}

bool CActorDrawInfo::IsEmpty() const { return m_look.m_alpha == lbl_8026B334 && m_look.m_renderFlags == 0 && !m_materials.Get(); }

CActorDrawInfo::~CActorDrawInfo() {}

int CActorDrawInfo::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__14CActorDrawInfo); }

bool CActorDrawInfo::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__14CActorDrawInfo) != 0; }

void CActorDrawInfo::Add(const CMaterialChange& change) {
    if (!m_materials.Get())
        m_materials.Set(new CMaterialChanges);
    m_materials->Add(change);
}
