#include "game/game_allocator.hpp"
#include "game/x_string.hpp"

extern const char lbl_80275CC0[];

extern "C" {
void* __ct__31CVexxSpecialCaseLinkConditionalFv(void* self);
}

class CGameConditional {
public:
    static CGameConditional* CreateLinkConditional(const char* name);

    char pad[0x8];
    int m_type;
};

CGameConditional* CGameConditional::CreateLinkConditional(const char* name)
{
    CGameConditional* cond = 0;
    if (x_stricmp(name, lbl_80275CC0) == 0)
    {
        cond = (CGameConditional*)__ct__31CVexxSpecialCaseLinkConditionalFv(CGameClassAllocator::operator new(0x2C));
        cond->m_type = 0xD;
    }
    return cond;
}
