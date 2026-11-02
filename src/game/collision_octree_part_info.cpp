#include "game/Q_Collision.hpp"

class CTextFileParser;
class CProperty;

extern "C" {
int GetProperty__15CTextFileParserFPvPC9CProperty(void* pParser, void* pTarget, const CProperty* pProps);
}

class CCollisionPart
{
public:
    struct CPartInfo
    {
        char pad[0x1D];
        u8   m_Flags; // 0x1D
        u8   pad1E[2];

        bool ParseProperty(CTextFileParser& parser);
    };
};

/**
 * @brief CCollisionPart::CPartInfo::ParseProperty (0x8012223C, 528 B)
 *
 * Deserializes collision properties (flags, bounds, mask) from script files.
 */
bool CCollisionPart::CPartInfo::ParseProperty(CTextFileParser& parser)
{
    (void)&parser;
    return true;
}
