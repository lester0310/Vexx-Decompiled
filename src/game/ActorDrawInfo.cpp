// Vexx (GJXP51) - CActorDrawInfo: transparency, render flags and changed materials of an actor
// INFERRED: the file name, from the class.
// Range: 0x800FE158 - 0x800FE340 (488 bytes, 8 functions)
#include "game/actor_parts.hpp"

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026B1BC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B1E8[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B204 = 0.0f;
extern const char lbl_8026B208[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B234[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026B250[] = "Filename not saved in release builds.";
extern const char lbl_8026B278[] = "Blocking on an async load for CRC=%x.\n";
}

extern "C" {
extern const CProperty m_MemberProperties__14CActorDrawInfo[]; // a_alp, a_rnf
}

CActorDrawInfo::CActorDrawInfo() { Initialize(); }

extern "C" {
extern const char lbl_8026B2A0[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026B2CC[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026B2E8 = 0.0f;
extern const CProperty m_MemberProperties__14CActorDrawInfo[] = {
    {"a_alp", 13, 4, 0},
    {"a_rnf", 4, 8, 0},
    {0, 0, 0, 0},
};
}

void CActorDrawInfo::Initialize() {
    m_look.m_alpha = 1.0f;
    m_look.m_renderFlags = 0;
}

// Name INFERRED (not recovered): class from the PS2 build, method name is ours.
CActorDrawInfo& CActorDrawInfo::operator=(const CActorDrawInfo& other) {
    m_look = other.m_look;
    return *this;
}

// No code of the game reads these
extern "C" {
extern const float lbl_8026B330 = 1.0f;
}

bool CActorDrawInfo::IsEmpty() const { return m_look.m_alpha == 1.0f && m_look.m_renderFlags == 0 && !m_materials.Get(); }

CActorDrawInfo::~CActorDrawInfo() {}

int CActorDrawInfo::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__14CActorDrawInfo); }

bool CActorDrawInfo::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__14CActorDrawInfo) != 0; }

void CActorDrawInfo::Add(const CMaterialChange& change) {
    if (!m_materials.Get())
        m_materials.Set(new CMaterialChanges);
    m_materials->Add(change);
}
