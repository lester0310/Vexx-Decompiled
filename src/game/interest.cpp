// Vexx (GJXP51) - CInterest: how much an actor interests others
// Range: 0x801023BC - 0x80102474 (184 bytes, 4 functions)
#include "game/actor_parts.hpp"

extern "C" {
extern const CProperty lbl_8026C2AC[];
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

int CInterest::ParseProperty(CTextFileParser& parser) { return ReadProperties(this, parser, lbl_8026C2AC); }

bool CInterest::IsEmpty() const { return m_interest == lbl_8026C2D0; }

bool CInterest::IsProperty(const CTextFileParser& parser) { return parser.IsProperty(lbl_8026C2AC) != 0; }
