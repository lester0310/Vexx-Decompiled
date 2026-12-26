#include "game/game_allocator.hpp"
#include "game/x_string.hpp"

extern "C" {
void* __ct__31CVexxSpecialCaseLinkConditionalFv(void* self);
}

class CGameConditional {
public:
    static CGameConditional* CreateLinkConditional(const char* name);

    char pad[0x8];
    int m_type;
};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80275C78[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275CA4[] = "OS HALTED in DebugHalt()\n";
}

CGameConditional* CGameConditional::CreateLinkConditional(const char* name)
{
    CGameConditional* cond = 0;
    if (x_stricmp(name, "lc_vsc") == 0)
    {
        cond = (CGameConditional*)__ct__31CVexxSpecialCaseLinkConditionalFv(CGameClassAllocator::operator new(0x2C));
        cond->m_type = 0xD;
    }
    return cond;
}
