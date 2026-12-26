// Vexx (GJXP51) - CInterest: how much an actor interests others
// INFERRED: the file name, from the class.
// Range: 0x801023BC - 0x80102474 (184 bytes, 4 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__9CInterest[];
}

class CInterest : public CGameClassAllocator {
public:
    CInterest();
    int ParseProperty(CTextFileParser& parser);
    bool IsEmpty() const;
    static bool IsProperty(const CTextFileParser& parser);

private:
    float m_interest; // 4
};

extern "C" {
extern const char lbl_8026C258[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026C284[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026C2A0 = 0.0f;
extern const CProperty m_MemberProperties__9CInterest[] = {
    {"Inte", 13, 4, 0},
    {0, 0, 0, 0},
};
}

CInterest::CInterest() : m_interest(0.0f) {}

int CInterest::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__9CInterest); }

bool CInterest::IsEmpty() const { return m_interest == 0.0f; }

bool CInterest::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__9CInterest) != 0; }

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8026C2D4[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026C300[] = "OS HALTED in DebugHalt()\n";
extern const float lbl_8026C31C = 0.0f;
extern const char lbl_8026C320[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_8026C34C[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026C368[] = "Filename not saved in release builds.";
}
