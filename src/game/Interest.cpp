// Vexx (GJXP51) - CInterest: how much an actor interests others
// INFERRED: the file name, from the class.
// Range: 0x801023BC - 0x80102474 (184 bytes, 4 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty m_MemberProperties__9CInterest[];
extern const float lbl_8026C2CC; // 0.0
extern const float lbl_8026C2D0; // 0.0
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

CInterest::CInterest() : m_interest(lbl_8026C2CC) {}

int CInterest::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, m_MemberProperties__9CInterest); }

bool CInterest::IsEmpty() const { return m_interest == lbl_8026C2D0; }

bool CInterest::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(m_MemberProperties__9CInterest) != 0; }
