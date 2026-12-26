
extern "C" {
int x_stricmp__FPCcT0(const char*, const char*);
void* __nw__19CGameClassAllocatorUi(unsigned int);
void* __ct__15CHitByVexxCauseFv(void*);
void* __ct__19CHitByCreatureCauseFv(void*);
void* __ct__23CVexxCountdownLinkCauseFv(void*);
void* __ct__29CVexxMessageStateChangedCauseFv(void*);
void* __ct__19CVexxKilledCreatureFv(void*);
}

class CGameCause {
public:
    int unknown0[3];
    short m_kind;  // 12

    static CGameCause* CreateCause(const char* name);
};

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_80275A80[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80275AAC[] = "OS HALTED in DebugHalt()\n";
}

CGameCause* CGameCause::CreateCause(const char* name) {
    CGameCause* cause = 0;
    if (x_stricmp__FPCcT0(name, "JHit") == 0) {
        cause = (CGameCause*)__ct__15CHitByVexxCauseFv(__nw__19CGameClassAllocatorUi(0x20));
        cause->m_kind = 0x2F;
    } else if (x_stricmp__FPCcT0(name, "JCHit") == 0) {
        cause = (CGameCause*)__ct__19CHitByCreatureCauseFv(__nw__19CGameClassAllocatorUi(0x20));
        cause->m_kind = 0x30;
    } else if (x_stricmp__FPCcT0(name, "Jcntdwn") == 0) {
        cause = (CGameCause*)__ct__23CVexxCountdownLinkCauseFv(__nw__19CGameClassAllocatorUi(0x18));
        cause->m_kind = 0x31;
    } else if (x_stricmp__FPCcT0(name, "Vmsg") == 0) {
        cause = (CGameCause*)__ct__29CVexxMessageStateChangedCauseFv(__nw__19CGameClassAllocatorUi(0x18));
        cause->m_kind = 0x32;
    } else if (x_stricmp__FPCcT0(name, "JKill") == 0) {
        cause = (CGameCause*)__ct__19CVexxKilledCreatureFv(__nw__19CGameClassAllocatorUi(0x14));
        cause->m_kind = 0x33;
    }
    return cause;
}
